/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/string_util/EnvAccess.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "GX1DiagPatLoader.h" // 1st include to assure can compile standalone.
#include <iomanip>

using namespace LTXC;
using namespace GX1DiagPatPsr;
using GX1DiagPatPsr::GX1DiagPatLoader;
using namespace LTXC::PHX_GX1::SEG1::STG;

#define PPDEBUG 1

namespace {
  const int MrkrDisabled = TG_DRV_MSK; // Value = 0, with marker disabled

  unsigned int convCountVal(const char *strVal, bool *report = NULL) {
    char *endPtr;
    unsigned int val = strtoul(strVal, &endPtr, 0);
    if (*endPtr != '\0') {
      if (report)
	*report = false;
      else
	std::cout << "Invalid count/address number - " << strVal << std::endl;
    }
    else if (report)
      *report = true;
    return val;
  }
}

GX1DiagPatLoader *GX1DiagPatLoader::_instance(0);

GX1DiagPatLoader &GX1DiagPatLoader::instance()
{
  if (!_instance)
    _instance = new GX1DiagPatLoader;
  return *_instance;
}

//--------------------------------------------------------------------------------------------
GX1DiagPatLoader::GX1DiagPatLoader() : _kapPresent(false), _dbg(false)
{
}

GX1DiagPatLoader::~GX1DiagPatLoader() {
}

const LabelMap &GX1DiagPatLoader::getLabelMap(const std::string &labelStr) {
  PatternMap::iterator iter(_pattMap.find(labelStr));
  if (iter == _pattMap.end())
    COSMOS_THROW(Cosmos::RuntimeError, 
		 "Unable to find requested pattern: ", labelStr);
  const GX1DiagPatternRec *patRec(iter->second);
  return(patRec -> getLabels());
}

namespace {
	const Cosmos::KeyNameToken &_tType       (Cosmos::KeyNameToken::get("Type", false));
	const Cosmos::KeyNameToken &_tHwType     (Cosmos::KeyNameToken::get("HwType", false));
	const Cosmos::KeyNameToken &_tSegment    (Cosmos::KeyNameToken::get("Segment", false));
	const Cosmos::KeyNameToken &_tLoadAddr   (Cosmos::KeyNameToken::get("LoadAddress", false));
	const Cosmos::KeyNameToken &_tVector     (Cosmos::KeyNameToken::get("Vector", false));
	const Cosmos::KeyNameToken &_tLabel      (Cosmos::KeyNameToken::get("Label", false));
	const Cosmos::KeyNameToken &_tTimeSet    (Cosmos::KeyNameToken::get("TS", false));
	const Cosmos::KeyNameToken &_tPatternSelect    (Cosmos::KeyNameToken::get("PS", false));
	const Cosmos::KeyNameToken &_tPattern    (Cosmos::KeyNameToken::get("Pattern", false));
	const Cosmos::KeyNameToken &_tAction     (Cosmos::KeyNameToken::get("uInst", false));
	const Cosmos::KeyNameToken &_tPatName    (Cosmos::KeyNameToken::get("Name", false));
	const Cosmos::KeyNameToken &_tPatternRec (Cosmos::KeyNameToken::get("Pattrec", false));
	const Cosmos::KeyNameToken &_tTiming     (Cosmos::KeyNameToken::get("Timing", false));
	const Cosmos::KeyNameToken &_tPeriod     (Cosmos::KeyNameToken::get("Period", false));
	const Cosmos::KeyNameToken &_tTimeSect   (Cosmos::KeyNameToken::get("Timeset", false));
	const Cosmos::KeyNameToken &_tChans      (Cosmos::KeyNameToken::get("Chans", false));
	const Cosmos::KeyNameToken &_tTimeTx     (Cosmos::KeyNameToken::get("TX", false));
	const Cosmos::KeyNameToken &_tTimeRx     (Cosmos::KeyNameToken::get("RX", false));
	const Cosmos::KeyNameToken &_tTimeEn     (Cosmos::KeyNameToken::get("EN", false));
	const Cosmos::KeyNameToken &_tPalette    (Cosmos::KeyNameToken::get("Palette", false));
	const Cosmos::KeyNameToken &_tFormat     (Cosmos::KeyNameToken::get("Format", false));
	const Cosmos::KeyNameToken &_tTGData     (Cosmos::KeyNameToken::get("TGData", false));
	const Cosmos::KeyNameToken &_tTGIO       (Cosmos::KeyNameToken::get("TGIO", false));
	const Cosmos::KeyNameToken &_tTGExp      (Cosmos::KeyNameToken::get("Exp", false));
	const Cosmos::KeyNameToken &_tTGMask     (Cosmos::KeyNameToken::get("Mask", false));
	const Cosmos::KeyNameToken &_tSequence   (Cosmos::KeyNameToken::get("Sequence", false));
	const Cosmos::KeyNameToken &_tList       (Cosmos::KeyNameToken::get("List", false));
	const Cosmos::KeyNameToken &_tStopFail   (Cosmos::KeyNameToken::get("StopOnFail", false));
	const Cosmos::KeyNameToken &_tIgFCnt     (Cosmos::KeyNameToken::get("IGNFCount", false));
	const Cosmos::KeyNameToken &_tTrigCnt    (Cosmos::KeyNameToken::get("TRIGCount", false));
	const Cosmos::KeyNameToken &_tStopCnt    (Cosmos::KeyNameToken::get("STOPCount", false));
	const Cosmos::KeyNameToken &_tHC         (Cosmos::KeyNameToken::get("HC", false));
	const Cosmos::KeyNameToken &_tDC         (Cosmos::KeyNameToken::get("DC", false));
	const Cosmos::KeyNameToken &_tStart      (Cosmos::KeyNameToken::get("Start", false));
	const Cosmos::KeyNameToken &_tEnd        (Cosmos::KeyNameToken::get("End", false));
	const Cosmos::KeyNameToken &_tIgf        (Cosmos::KeyNameToken::get("IGNF", false));
	const Cosmos::KeyNameToken &_tRpt        (Cosmos::KeyNameToken::get("RPT", false));
	const std::string _tOn("ON");
	const std::string _tOff("OFF");
	const std::string _tPrev("PREV");
        const std::string _tLTS("LTS");
        const std::string _tFS("FS");
	const std::string _tParallel("Parallel");
	const std::string _tScan("Scan");
}

void GX1DiagPatLoader::pushJmpTarget(int segIdx, const std::string addr, int cacheSize) {
  jmpTargetPair target = std::make_pair(addr, cacheSize);
  _jmpTarget[segIdx].push_back(target);
}

void GX1DiagPatLoader::processTimingTag(Cosmos::XmlParser::TagSection *secTag) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	std::string instrName,timingName;
	GX1DiagTimingBlk *timingBlk;
	unsigned int k;
	int defPeriod(0);
	timingBlk = new GX1DiagTimingBlk();
	for (k = 0;k < tagList.size();k++) {
	  Cosmos::XmlParser::TagSection *secTag = tagList[k];
	  if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
	    if (secTag -> keyToken() == _tHwType) {
	      instrName = secTag -> contents().c_str();
	    }
	    else if (secTag -> keyToken() == _tPatName) {
	      timingName = secTag -> contents().c_str();
	    }
	    else if (secTag -> keyToken() == _tPeriod) {
	      defPeriod = GX1DiagTimingRec::parseEngString(secTag -> contents().c_str());
	    }
	    else if (secTag -> keyToken() == _tSegment) {
	      timingBlk -> setSegment(secTag -> contents().c_str());
	    }
	    else
	      std::cout << "Unsupported Timing attribute name " << secTag -> keyToken() << std::endl;
	  }
	  else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
	    const std::string &tagStr(secTag -> keyToken().getName());
	    if (tagStr.compare(0,_tLTS.size(), _tLTS) == 0) {
	      //	      std::cout << "Got LTS section " << secTag -> keyToken().getName() << std::endl;
	      processTimingSection(secTag, timingBlk, defPeriod);
	    }
	    else
	      std::cout << "Unsupported Timing section tag name " << secTag -> keyToken() << std::endl;
	  }
	  else
	    std::cout << "Malformed XML file" << std::endl;
	}
	_timingVec.push_back(timingBlk);
	if (_dbg && timingBlk)
	  timingBlk -> printBlock();
}

void GX1DiagPatLoader::processTimingSection(Cosmos::XmlParser::TagSection *secTag, GX1DiagTimingBlk *timingBlk, int defPeriod)
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	int period = defPeriod; // Local time set period, overrides block default period
	char *endPtr;
	char *tokStr = strdup(secTag -> keyToken().getName().substr(3).c_str());
	unsigned int sectionNum = strtoul(tokStr, &endPtr, 10);
	if (*endPtr != '\0') {
	  std::cout << "Invalid LTS number - " << secTag -> keyToken().getName() << ", valid values are LTS0 - LTS63." << std::endl;
	  free(tokStr);
	  return;
	}
	free(tokStr);
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
		  if (secTag -> keyToken() == _tPeriod) {
		    period = GX1DiagTimingRec::parseEngString(secTag -> contents().c_str());
		  }
		  else
		    std::cout << "Unsupported timing LTSx attribute name " << secTag -> keyToken() << std::endl;
		}
		else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
			if ((secTag -> keyToken() == _tTimeSect)) {
			  processTimeSet(secTag, timingBlk, sectionNum, period);
			}
			else
			  std::cout << "Unsupported LTSx section tag name " << secTag -> keyToken() << std::endl;
		}
	}
}

void GX1DiagPatLoader::processTimeSet(Cosmos::XmlParser::TagSection *secTag, GX1DiagTimingBlk *timingBlk, unsigned int sectionNum, int defPeriod)
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	int tx = MrkrDisabled, rx = MrkrDisabled, en = MrkrDisabled, period = defPeriod;
	Cosmos::BitMask chans;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
		  if (secTag -> keyToken() == _tChans) {
		    chans = secTag -> contents().c_str();
		  }
		  else if (secTag -> keyToken() == _tTimeTx) {
		    tx = GX1DiagTimingRec::parseEngString(secTag -> contents().c_str());
		  }
		  else if (secTag -> keyToken() == _tTimeRx) {
		    rx = GX1DiagTimingRec::parseEngString(secTag -> contents().c_str());
		  }
		  else if (secTag -> keyToken() == _tTimeEn) {
		    en = GX1DiagTimingRec::parseEngString(secTag -> contents().c_str());
		  }
		  else if (secTag -> keyToken() == _tPeriod) {
		    period = GX1DiagTimingRec::parseEngString(secTag -> contents().c_str());
		  }
		  else
		    std::cout << "Unsupported timing Timeset attribute name " << secTag -> keyToken() << std::endl;
		}
		else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
		  std::cout << "Unsupported Timeset section tag " << secTag -> keyToken() << std::endl;
		}
	}
	for (Cosmos::BitMask::iterator iter(chans.begin()); iter != chans.end(); iter++)
	  timingBlk -> setValue(*iter, sectionNum, tx, rx, en, period);
}

void GX1DiagPatLoader::processPatternTag(Cosmos::XmlParser::TagSection *secTag) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	std::string patType, patName, timeSet, pattSel;
	bool kapType(false);
	unsigned int k;
	int loadAddr(-1);
	std::string segments("1-3");
	GX1DiagPatternRec *patRec(NULL);
	vecList.clear();
	//	Cosmos::ArrayOfInt *vecImageSeg1(NULL);
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
		  if (secTag -> keyToken() == _tType) {
		    patType = secTag -> contents().c_str();
		    if (patType.compare("KAP") == 0) {
		      kapType = true;
		      if (_kapPresent)
			std::cout << "Only one KAP pattern allowed." << std::endl;
		      _kapPresent = true;
		    }
		  }
		  else if (secTag -> keyToken() == _tLoadAddr) {
		    loadAddr = convCountVal(secTag -> contents().c_str());
		  }
		  else if (secTag -> keyToken() == _tPatName) {
		    patName = secTag -> contents().c_str();
		  }
		  else if (secTag -> keyToken() == _tTimeSet) {
		    timeSet = secTag -> contents().c_str();
		  }
		  else if (secTag -> keyToken() == _tPatternSelect) {
		    pattSel = secTag -> contents().c_str();
		  }
		  else if (secTag -> keyToken() == _tSegment) {
		    segments = secTag -> contents().c_str();
		  }
		  else
		    std::cout << "Unsupported Pattern attribute name " << secTag -> keyToken() << std::endl;
		}
		else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
			if ((secTag -> keyToken() == _tPatternRec)) {
			  if (!patRec)
			    patRec = new GX1DiagPatternRec(timeSet, pattSel, loadAddr, kapType);
			  processPatternRec(secTag, patRec);
			  patRec -> setSegment(segments);
			}
			else
			  std::cout << "Unsupported section tag name " << secTag -> keyToken() << std::endl;
		}
		else
			std::cout << "Malformed XML file" << std::endl;
	}
	Cosmos::BitMask segmentMask(segments);
	if (vecList.size() > 0) {
	  patRec->resize((((vecList.size() - 1) / 8) + 1) * 64);
	  for (int vecElem(0);vecElem < patRec->size();vecElem++) {
	    (*patRec)[vecElem] = 0;
	  }
	  for (int vecListIdx(0);vecListIdx < vecList.size();vecListIdx++) {
	    if (vecList[vecListIdx]->getJmp()) {
	      std::string labelStr(vecList[vecListIdx]->getJmpLabel());
	      if (labelStr == "KAP") {
		  vecList[vecListIdx]->setJmp(-1);
	      }
	      else {
		const LabelMap &labelMap(patRec -> getLabels());
		LabelMap::const_iterator iter(labelMap.find(labelStr));
		if (iter == labelMap.end())
		  std::cout << "Undefined JMP label: " << labelStr << std::endl;
		else {
		  for (Cosmos::BitMask::iterator segIter(segmentMask.begin()); segIter != segmentMask.end(); segIter++)
		    pushJmpTarget(*segIter, labelStr, vecListIdx-iter->second); // Record jump targets so the JMP cache can be programmed later. The location of the jump is recorded because the vector needs to be modified based on the programming of the jump target cache
		}
	      }
	    }
	    for (int vecIdx(0);vecIdx < 64;vecIdx++) {
	      for (int bitIdx(0);bitIdx < 3;bitIdx++) {
		(*patRec)[((vecListIdx/8)*64)+(bitIdx*16)+(vecIdx/4)] |= ((vecList[vecListIdx] -> data[vecIdx] & (1 << bitIdx)) ? 1 : 0) << (vecListIdx%8) + ((vecIdx%4)*8);
	      }
	    }
	    (*patRec)[((vecListIdx/8)*64)+48+((vecListIdx%8)*2)] = vecList[vecListIdx] -> getOpcode() & 0xFFFFFFFF;
	    (*patRec)[((vecListIdx/8)*64)+49+((vecListIdx%8)*2)] = vecList[vecListIdx] -> getOpcode() >> 32;
	  }
	  std::pair<PatternMap::iterator,bool> ret;
	  if (!patName.size())
	    patName = "Default";
	  ret = _pattMap.insert(PatternPair(patName,patRec));
	  if (_firstPattern.size() == 0)
	    _firstPattern = patName;
	  if (ret.second)
	    _pattVec.push_back(patRec);
	  else
	    std::cout << "Duplicate pattern name " << patName << std::endl;
	}
}

void GX1DiagPatLoader::processPatternRec(Cosmos::XmlParser::TagSection *secTag, GX1DiagPatternRec *patRec)
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;

	GX1DiagPatPsr::Vector *thisVec(new GX1DiagPatPsr::Vector(patRec, 64));
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
		  if (secTag -> keyToken() == _tLabel) {
		    GX1DiagTokenParser labelParser(secTag -> contents().c_str(), ' ');
		    std::string labelStr(labelParser.pop());
		    while (labelStr.size()) {
		      if (!patRec -> setLabel(labelStr, vecList.size()))
			std::cout << "Duplicate pattern label: " << labelStr << std::endl;
		      labelStr = labelParser.pop();
		    }
		  }
		  else if (secTag -> keyToken() == _tVector) {
		    thisVec -> parsePinData(secTag -> contents().c_str());
		    vecList.push_back(thisVec);
		  }
		  else if (secTag -> keyToken() == _tAction) {
		    thisVec -> parseMicroInst(secTag -> contents().c_str());
		  }
		  else if (secTag -> keyToken() == _tTimeSet) {
		    thisVec -> parseTimeSet(secTag -> contents().c_str());
		  }
		  else if (secTag -> keyToken() == _tPatternSelect) {
		    thisVec -> parsePatternSelect(secTag -> contents().c_str());
		  }
		  else
		    std::cout << "Unsupported patternrec attribute name " << secTag -> keyToken() << std::endl;
		}
	}
}

void GX1DiagPatLoader::processPaletteTag(Cosmos::XmlParser::TagSection *secTag) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	std::string instrName;
	GX1DiagPatternPalette *paletteBlk = new GX1DiagPatternPalette();
	for (k = 0;k < tagList.size();k++) {
	  Cosmos::XmlParser::TagSection *secTag = tagList[k];
	  if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
	    if (secTag -> keyToken() == _tHwType) {
	      instrName = secTag -> contents().c_str();
	    }
	    else if (secTag -> keyToken() == _tSegment) {
	      paletteBlk -> setSegment(secTag -> contents().c_str());
	    }
	    else
	      std::cout << "Unsupported Palette attribute name " << secTag -> keyToken() << std::endl;
	  }
	  else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
	    if (secTag -> keyToken() == _tFormat) {
	      processPaletteFmt(secTag, *paletteBlk);
			  //			  std::cout << "Got '" << secTag -> keyToken() << "' tag" << std::endl;
	    }
	    else
	      std::cout << "Unsupported Palette section tag name " << secTag -> keyToken() << std::endl;
	  }
	  else
	    std::cout << "Malformed XML file" << std::endl;
	}
	_paletteVec.push_back(paletteBlk);
	if (_dbg && paletteBlk)
	  paletteBlk -> printBlock();
}

void GX1DiagPatLoader::processPaletteFmt(Cosmos::XmlParser::TagSection *secTag, GX1DiagPatternPalette &paletteBlk) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	Cosmos::BitMask chansMask;
	for (k = 0;k < tagList.size();k++) {
	  Cosmos::XmlParser::TagSection *secTag = tagList[k];
	  if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
	    if (secTag -> keyToken() == _tChans) {
	      chansMask = secTag -> contents().c_str();
	    }
	    else
	      std::cout << "Unsupported Palette attribute name " << secTag -> keyToken() << std::endl;
	  }
	  else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
	    const std::string &tagStr(secTag -> keyToken().getName());
	    if (tagStr.compare(0,_tFS.size(), _tFS) == 0) {
	      if (!chansMask.any()) {
		std::cout << "Must have Chans specified " << secTag -> keyToken().getName() << std::endl;
	      }
	      else {
		//		std::cout << "Got FS section " << secTag -> keyToken().getName() << std::endl;
		processPaletteChan(secTag, chansMask, paletteBlk);
	      }
	    }
	    else
	      std::cout << "Unsupported Palette Format section tag name " << secTag -> keyToken() << std::endl;
	  }
	  else
	    std::cout << "Malformed XML file" << std::endl;
	}
}

int convPatFmt(const char *fmtStr, bool msk = false, bool exp = false)
{
  if (strlen(fmtStr) > 1) {
    std::cout << "Incorrect TG format size" << std::endl;
    return 0;
  }
  switch (*fmtStr) {
  case '0':
    return 0;
  case '1':
    return 1;
  case '2':
    if (msk) {
      std::cout << "TG format 'TGMask' can only have values 0 and 1." << std::endl;
      return 0;
    }
    return 2;
  case '3':
    if (!exp) {
      std::cout << "Only 'Exp' can have the value 3." << std::endl;
      return 0;
    }
    return 3;
  default:
    std::cout << "Invalid TG format value" << std::endl;
  }
  return 0;
}

void GX1DiagPatLoader::processPaletteChan(Cosmos::XmlParser::TagSection *secTag, Cosmos::BitMask &chans, GX1DiagPatternPalette &paletteBlk) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	char *endPtr;
	char *tokStr = strdup(secTag -> keyToken().getName().substr(_tFS.size()).c_str());
	unsigned int sectionNum = strtoul(tokStr, &endPtr, 10);
	if (*endPtr != '\0' || sectionNum > 7) {
	  std::cout << "Invalid FS number - " << secTag -> keyToken().getName() << ", valid values are FS0 - FS7." << std::endl;
	  free(tokStr);
	  return;
	}
	free(tokStr);
	unsigned int datFmt(GX1DiagPaletteChan::datDef[sectionNum]), ioFmt(GX1DiagPaletteChan::ioDef[sectionNum]), expFmt(GX1DiagPaletteChan::expDef[sectionNum]), mskFmt(GX1DiagPaletteChan::mskDef[sectionNum]);
	for (int k = 0;k < tagList.size();k++) {
	  Cosmos::XmlParser::TagSection *secTag = tagList[k];
	  if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
	    if (secTag -> keyToken() == _tTGData) {
	      datFmt = convPatFmt(secTag -> contents().c_str());
	    }
	    else if (secTag -> keyToken() == _tTGIO) {
	      ioFmt = convPatFmt(secTag -> contents().c_str());
	    }
	    else if (secTag -> keyToken() == _tTGExp) {
	      expFmt = convPatFmt(secTag -> contents().c_str(), false, true);
	    }
	    else if (secTag -> keyToken() == _tTGMask) {
	      mskFmt = convPatFmt(secTag -> contents().c_str(), true);
	    }
	    else
	      std::cout << "Unsupported Palette Channel attribute name " << secTag -> keyToken() << std::endl;
	  }
	  else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
	    std::cout << "Unsupported Palette Channel section tag name " << secTag -> keyToken() << std::endl;
	  }
	  else
	    std::cout << "Malformed XML file" << std::endl;
	}
	for (Cosmos::BitMask::iterator iter(chans.begin()); iter != chans.end(); iter++)
	  paletteBlk.setValue(*iter, sectionNum, datFmt << TG_FMT_DAT_OFFSET | ioFmt << TG_FMT_IOEN_OFFSET | expFmt << TG_FMT_EXP_OFFSET | mskFmt << TG_FMT_MSK_OFFSET);
}

void GX1DiagPatLoader::processSequenceSeg(Cosmos::XmlParser::TagSection *secTag, GX1DiagSequenceRec &sequenceRec) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	GX1DiagSequenceSeg *sequenceSeg = new(GX1DiagSequenceSeg);
	sequenceRec.addSeg(sequenceSeg);
	for (k = 0;k < tagList.size();k++) {
	  Cosmos::XmlParser::TagSection *secTag = tagList[k];
	  if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
	    if (secTag -> keyToken() == _tHC) {
	      sequenceSeg -> setHC(secTag -> contents().c_str());
	    }
	    else if (secTag -> keyToken() == _tDC) {
	      sequenceSeg -> setDC(secTag -> contents().c_str());
	    }
	    else if (secTag -> keyToken() == _tStart) {
	      sequenceSeg -> setStartAddr(secTag -> contents().c_str());
	    }
	    else if (secTag -> keyToken() == _tEnd) {
	      sequenceSeg -> setEndAddr(secTag -> contents().c_str());
	    }
	    else if (secTag -> keyToken() == _tIgf) {
	      sequenceSeg -> setIgnf(secTag -> contents().c_str());
	    }
	    else if (secTag -> keyToken() == _tRpt) {
	      sequenceSeg -> setRpt(convCountVal(secTag -> contents().c_str()));
	    }
	    else
	      std::cout << "Unsupported Sequence attribute name " << secTag -> keyToken() << std::endl;
	  }
	  else
	    std::cout << "Malformed XML file" << std::endl;
	}
}

void GX1DiagPatLoader::processSequenceList(Cosmos::XmlParser::TagSection *secTag, GX1DiagSequenceBlk &sequenceBlk) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	GX1DiagSequenceRec::SeqType seqType(GX1DiagSequenceRec::NoType);
	GX1DiagSequenceRec *sequenceRec = new(GX1DiagSequenceRec);
	for (k = 0;k < tagList.size();k++) {
	  Cosmos::XmlParser::TagSection *secTag = tagList[k];
	  if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
	    if (secTag -> keyToken() == _tType) {
	      if (secTag -> contents().c_str() == _tParallel)
		seqType = GX1DiagSequenceRec::Parallel;
	      else if (secTag -> contents().c_str() == _tScan)
		seqType = GX1DiagSequenceRec::Scan;
	      else
		std::cout << "Unsupported Sequence List type " << secTag -> contents().c_str() << std::endl;
	    }
	    else if (secTag -> keyToken() == _tLoadAddr) {
	      sequenceRec -> setLoadAddr(convCountVal(secTag -> contents().c_str()));
	    }
	    else if (secTag -> keyToken() == _tStopFail) {
	      if (secTag -> contents().c_str() == _tOn) {
		sequenceRec -> setStopFail();
	      }
	      else if (secTag -> contents().c_str() != _tOff)
		std::cout << "Unsupported StopOnFail value " << secTag -> contents().c_str() << std::endl;
	    }
	    else if (secTag -> keyToken() == _tIgFCnt) {
	      sequenceRec -> setIgnfCount(convCountVal(secTag -> contents().c_str()));
	    }
	    else if (secTag -> keyToken() == _tTrigCnt) {
	      sequenceRec -> setTrigCount(convCountVal(secTag -> contents().c_str()));
	    }
	    else if (secTag -> keyToken() == _tStopCnt) {
	      sequenceRec -> setStopCount(convCountVal(secTag -> contents().c_str()));
	    }
	    else
	      std::cout << "Unsupported Sequence attribute name " << secTag -> keyToken() << std::endl;
	  }
	  else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
	    if (secTag -> keyToken() == _tSegment) {
	      processSequenceSeg(secTag, *sequenceRec);
			  //			  std::cout << "Got '" << secTag -> keyToken() << "' tag" << std::endl;
	    }
	    else
	      std::cout << "Unsupported Sequence section tag name " << secTag -> keyToken() << std::endl;
	  }
	  else
	    std::cout << "Malformed XML file" << std::endl;
	}
	sequenceBlk.addRec(seqType, sequenceRec);
}

void GX1DiagPatLoader::processSequenceTag(Cosmos::XmlParser::TagSection *secTag) 
{
	Cosmos::XmlParser::TagList tagList(secTag -> tagList());
	unsigned int k;
	GX1DiagSequenceBlk *seqBlk(0);
	std::string instrName, seqName;
	for (k = 0;k < tagList.size();k++) {
	  Cosmos::XmlParser::TagSection *secTag = tagList[k];
	  if (secTag -> sectionType() == Cosmos::XmlParser::Attrib) {
	    if (secTag -> keyToken() == _tHwType) {
	      instrName = secTag -> contents().c_str();
	    }
	    else if (secTag -> keyToken() == _tPatName) {
	      std::pair<SequenceMap::iterator,bool> ret;
	      seqName = secTag -> contents().c_str();
	      seqBlk = new GX1DiagSequenceBlk(secTag -> contents().c_str());
	      ret = _seqMap.insert(SequencePair(seqName,seqBlk));
	      if (!ret.second) {
		delete seqBlk;
		seqBlk = 0;
		std::cout << "Duplicate Sequence name " << seqName << std::endl;
	      }
	    }
	    else
	      std::cout << "Unsupported Sequence attribute name " << secTag -> keyToken() << std::endl;
	  }
	  else if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
	    if (secTag -> keyToken() == _tList) {
	      if (!seqBlk)
		std::cout << "Sequence must have a name." << std::endl;
	      else
		processSequenceList(secTag, *seqBlk);
			  //			  std::cout << "Got '" << secTag -> keyToken() << "' tag" << std::endl;
	    }
	    else
	      std::cout << "Unsupported Sequence section tag name " << secTag -> keyToken() << std::endl;
	  }
	  else
	    std::cout << "Malformed XML file" << std::endl;
	}
	if (_dbg && seqBlk) {
	  std::cout << "Sequence block " << seqBlk -> getName() << std::endl;
	  seqBlk -> printBlock();
	}
}

const GX1DiagSequenceBlk &GX1DiagPatLoader::getSeqBlk(const std::string &seqStr) const {
  SequenceMap::const_iterator iter(_seqMap.find(seqStr));
  if (iter == _seqMap.end())
    COSMOS_THROW(Cosmos::RuntimeError, 
		 "Unable to find requested sequence: ", seqStr);
  return *(iter->second);
}

bool GX1DiagPatLoader::addPLabels(const LabelMap &labels, int idx, int loadAddr) {
  bool fail(0);
  for (LabelMap::const_iterator lIter(labels.begin());lIter != labels.end();lIter++) {
    fail |= _pLabels[idx].insert(LabelMapPair((*lIter).first, (*lIter).second + loadAddr)).second;
  }
  return fail;
}

const GX1DiagPatternRec *GX1DiagPatLoader::getVecImage(const std::string &pattName) const
{
  PatternMap::const_iterator iter = _pattMap.find(pattName);
  if (iter == _pattMap.end())
    return NULL;
  return iter -> second;
}

const std::string GX1DiagPatLoader::getFirstPattern()
{
  return _firstPattern;
}

void GX1DiagPatLoader::processTagList(const Cosmos::XmlParser::TagList &tagList) {
	unsigned int k;
	for (k = 0;k < tagList.size();k++) {
		Cosmos::XmlParser::TagSection *secTag = tagList[k];
		if (secTag -> sectionType() == Cosmos::XmlParser::Tag) {
			if (secTag -> keyToken() == _tPattern) {
			  processPatternTag(secTag);
			}
			else if (secTag -> keyToken() == _tTiming) {
			  processTimingTag(secTag);
			  //			  std::cout << "Got '" << secTag -> keyToken() << "' tag" << std::endl;
			}
			else if (secTag -> keyToken() == _tPalette) {
			  processPaletteTag(secTag);
			  //			  std::cout << "Got '" << secTag -> keyToken() << "' tag" << std::endl;
			}
			else if (secTag -> keyToken() == _tSequence) {
			  processSequenceTag(secTag);
			  //			  std::cout << "Got '" << secTag -> keyToken() << "' tag" << std::endl;
			}
			else
			  std::cout << "Unsupported section tag name " << secTag -> keyToken() << " at this level" << std::endl;
		}
	}
}

//-------------------------------------------------------------------------------
bool GX1DiagPatLoader::scanXmlFiles(const std::string &pattFile)
{
	Cosmos::XmlParser myParser;
	StringList openErrs;
	StringList emptyFiles;
	typedef std::map<Cosmos::XmlParser::ParseErr::ErrType,StringList> ParseErrMap;
	std::map<Cosmos::XmlParser::ParseErr::ErrType,std::string> parseErrNames;
	ParseErrMap parseErrs;
	int parseErrCount(0);
	int fileCount(0);

	std::string dbgStr(Cosmos::EnvAccess::getStr("STG_DPL_DBG","0"));
	if (dbgStr != "0")
	  _dbg = true;
	else
	  _dbg = false;
	if (pattFile.empty()) return false;
	for (PatternVec::const_iterator pIter(_pattVec.begin());pIter != _pattVec.end();pIter++)
	  delete (*pIter);
	_pattVec.clear();
	_pattMap.clear();
	++fileCount;
	for (TimingVec::const_iterator tIter(_timingVec.begin());tIter != _timingVec.end();tIter++)
	  delete (*tIter);
	_timingVec.clear();
	for (PaletteVec::const_iterator aIter(_paletteVec.begin());aIter != _paletteVec.end();aIter++)
	  delete (*aIter);
	_paletteVec.clear();
	for (SequenceMap::const_iterator sIter(_seqMap.begin());sIter != _seqMap.end();sIter++)
	  delete (*sIter).second;
	_seqMap.clear();
	for (int idx(0);idx < 4;idx++) {
	  _pLabels[idx].clear();
	  _jmpTarget[idx].clear();
	}
	countList.clear();
	_kapPresent = false;
	Cosmos::XmlParser::FullFileBuffer parseFile(pattFile.c_str());
	if (!parseFile) {
	  openErrs.push_back(pattFile);
	  std::cout <<"**** testParser:: Cannot open file: "<<_pattFile<<std::endl
		    <<"                  "<<parseFile.errString()<<std::endl;
	  return false;
	}
	if (_dbg) {
	  std::cout <<"Parsing file: "<<pattFile<<std::endl;
	}
	Cosmos::XmlParser::TagSectionPtr treeRoot(myParser.parseFile(parseFile, false, true));

	const Cosmos::XmlParser::ParseErrList &errList(myParser.getErrors());

	if (treeRoot.valid()) {
	  if (_dbg) {
	    treeRoot->displayInfo(std::cout, false, "  ");
	    if (!countList.empty())
	      for(unsigned int i=0; i < countList.size(); ++i)
		std::cout<<"  Count["<<countList[i]<<"]= "
			 <<treeRoot->count(countList[i].c_str(), true) 
			 << std::endl;
	  }
	}
	else {
	  emptyFiles.push_back(pattFile);
	  std::cout<<"Warning:**** Empty file / non-xml file"<<std::endl;
	}

	if (!errList.empty()) {
	  std::cout<<"Error:*****************************************"<<std::endl;

	  Cosmos::XmlParser::ParseErr::ErrType maxErrType(Cosmos::XmlParser::ParseErr::Unknown);
	  for(unsigned int i = 0; i < errList.size(); ++i) {
	    std::cout<<"  "<<*errList[i]<<std::endl;			
	    Cosmos::XmlParser::ParseErr::ErrType etype(errList[i]->errType());
	    parseErrNames[etype] = errList[i]->errTypeName();
	    if (etype > maxErrType) maxErrType = etype;
	  }
	  parseErrs[maxErrType].push_back(pattFile);
	  parseErrCount++;
	}
	if (_dbg)
	  std::cout<<std::endl;

	if (treeRoot.valid()) {
	  processTagList(treeRoot -> tagList());
	}
	else {
	  std::cout << "Invalid instrument revision Xml file." << std::endl;
	}
	if (!openErrs.empty() || !parseErrs.empty()) {
		std::string badFile;
		if (!openErrs.empty()) badFile = openErrs.front();
		else badFile = parseErrs.begin()->second.front();
		std::cout<<std::endl;
		std::cerr << "Xml errors detected, first bad file: \n  "<<badFile<<std::endl;
		return false;
	}
	return true;
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
