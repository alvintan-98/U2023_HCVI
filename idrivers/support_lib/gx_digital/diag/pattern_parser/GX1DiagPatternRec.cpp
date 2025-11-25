/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "GX1DiagPatternRec.h" // 1st include to assure can compile standalone.
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include <iomanip>
#include <iostream>

using namespace LTXC;
using namespace LTXC::GX1DiagPatPsr;
using namespace LTXC::PHX_GX1::SEG1::STG;

bool GX1DiagPatternRec::setLabel(const std::string &label, int addr) {
  return _labels.insert(LabelMapPair(label,addr)).second;
}

GX1DiagPatternRec::GX1DiagPatternRec(const std::string &timeSet, const std::string &pattSelect, int loadAddr, bool kapType) : _timeSet(0), _pattSelect(0), _segments("1-3"), _loadAddr(loadAddr), _kapType(kapType) {
  if (timeSet.empty())
    return;
  char *endPtr;
  unsigned int timeSel = strtoul(timeSet.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
  if (*endPtr != '\0') // Invalid number
    std::cout << "Invalid TS number: " << timeSet << std::endl;
  else {
    _timeSet = timeSel;
  }
  timeSel = strtoul(pattSelect.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
  if (*endPtr != '\0') // Invalid number
    std::cout << "Invalid PS number: " << timeSet << std::endl;
  else {
    _pattSelect = timeSel;
  }
  return;
}

GX1DiagPaletteChan::GX1DiagPaletteChan() : Cosmos::ArrayOfInt(8)
{
  for (int i = 0;i < 8;i++)
    (*this)[i] = datDef[i] << TG_FMT_DAT_OFFSET | ioDef[i] << TG_FMT_IOEN_OFFSET | expDef[i] << TG_FMT_EXP_OFFSET | mskDef[i] << TG_FMT_MSK_OFFSET;; // Initialize all standard format values
  return;
}

void GX1DiagPaletteChan::printPalette(void) const
{
  for (int i = 0;i < size();i++) {
    std::cout << std::hex << "0x" << std::setfill('0') << std::setw(8) << (*this)[i] << std::dec << std::setfill(' ');
    if (i % 8 == 7)
      std::cout << std::endl;
    else
      std::cout << " ";
  }
}

const int GX1DiagPaletteChan::datDef[] = {0,1,2,2,2,2,2,2};
const int GX1DiagPaletteChan::ioDef[] = {1,1,0,0,0,0,0,0};
const int GX1DiagPaletteChan::expDef[] = {0,0,2,3,0,1,0,0};
const int GX1DiagPaletteChan::mskDef[] = {1,1,0,0,0,0,1,1};

void GX1DiagPatternPalette::printBlock(void)
{
  for (int i = 0;i < 64;i++) {
    std::cout << "Format Palette Chan " << i << std::endl;
    _palette[i].printPalette();
  }
}
