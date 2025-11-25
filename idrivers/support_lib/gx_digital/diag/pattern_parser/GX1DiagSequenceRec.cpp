/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "GX1DiagSequenceRec.h" // 1st include to assure can compile standalone.
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include <iomanip>
#include <iostream>

using namespace LTXC;
using namespace LTXC::GX1DiagPatPsr;
using namespace LTXC::PHX_GX1::SEG1::STG;

namespace {
  const std::string _tOn("ON");
  const std::string _tOff("OFF");
  const std::string _tPrev("PREV");
}

void GX1DiagSequenceSeg::printSegment(void) const
{
  std::cout << "Segment. Start = " << _startAddr << ", End = " << _endAddr << ", RPT = " << _rpt << ", HC = " << (int)_hc << ", DC = " << (int)_dc << ", IGNF = " << (int)_ignf  << std::endl;
}

GX1DiagSequenceRec::~GX1DiagSequenceRec() {
  for (SegVec::iterator segIter(_segList.begin());segIter != _segList.end();segIter++)
    delete(*segIter);
}

void GX1DiagSequenceRec::printSequence(void) const
{
  std::cout << "Sequence. Load = " << _loadAddr << ", Trig = " << _trigCount << ", Ignore = " << _ignfCount << ", Stop = " << _stopCount << ", Stop Fail = " << ((_stopFail) ? "true." : "false.") << std::endl;
  for(std::vector<GX1DiagSequenceSeg*>::const_iterator iter(_segList.begin());iter != _segList.end();iter++) {
    (*iter) -> printSegment();
  }
}

GX1DiagSequenceBlk::~GX1DiagSequenceBlk() {
  for (SeqVec::iterator seqIter(_main.begin());seqIter != _main.end();seqIter++)
    delete(*seqIter);
  for (SeqVec::iterator seqIter(_scan.begin());seqIter != _scan.end();seqIter++)
    delete(*seqIter);
}

void GX1DiagSequenceBlk::printBlock(void) const
{
  std::cout << "Main sequence" << std::endl;
  for(std::vector<GX1DiagSequenceRec*>::const_iterator iter(_main.begin());iter != _main.end();iter++) {
    (*iter) -> printSequence();
  }
  std::cout << "Scan sequence" << std::endl;
  for(std::vector<GX1DiagSequenceRec*>::const_iterator iter(_scan.begin());iter != _scan.end();iter++) {
    (*iter) -> printSequence();
  }
}

void GX1DiagSequenceBlk::addRec(GX1DiagSequenceRec::SeqType seqType, GX1DiagSequenceRec *rec)
{
  if (seqType == GX1DiagSequenceRec::Parallel)
    _main.push_back(rec);
  else if (seqType == GX1DiagSequenceRec::Scan)
    _scan.push_back(rec);
}

GX1DiagSequenceSeg::initType GX1DiagSequenceSeg::convInit(const char *str)
{
  if (str == _tOn)
    return GX1DiagSequenceSeg::On;
  else if (str == _tOff)
    return GX1DiagSequenceSeg::Off;
  else if (str == _tPrev)
    return GX1DiagSequenceSeg::Prev;
  else
    std::cout << "Unsupported segment value " << str << std::endl;
  return GX1DiagSequenceSeg::Prev;
}

const unsigned int GX1DiagSequenceSeg::xlateSeg(void) const
{
  return _rpt | 0x1000000 | _hc << 16 | _dc << 18 | _ignf << 20;
}
