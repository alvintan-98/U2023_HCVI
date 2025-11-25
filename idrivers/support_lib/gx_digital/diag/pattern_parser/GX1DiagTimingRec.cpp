/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "GX1DiagTimingRec.h" // 1st include to assure can compile standalone.
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include <iomanip>
#include <iostream>
#include <math.h>                                               // for round()

using namespace LTXC;
using namespace LTXC::GX1DiagPatPsr;
using namespace LTXC::PHX_GX1::SEG1::STG;

int GX1DiagTimingRec::parseEngString(const char *val) {
  std::string valStr(val);
  return parseEngString(valStr);
}

int GX1DiagTimingRec::parseEngString(const std::string &valStr) {
  int mainStart(0);
  int mainEnd(valStr.find_first_not_of("0123456789."));
  std::string mainStr(valStr.substr(mainStart, mainEnd));
  if (mainStr.size() == 0) {
    std::cout << "Invalid timing value - " << valStr << std::endl;
    return -1;
  }
  double mainVal = strtod(mainStr.c_str(), NULL);
  double multiplier(1.0);
  int decEnd(mainEnd);
    /*
    int decVal(0);
    if (valStr.size() > decStart && valStr[decStart] == '.') {
      decStart++;
      decEnd = valStr.find_first_not_of("0123456789", decStart);
      std::string decStr(valStr.substr(decStart, decEnd));
      if (decStr.size() > 0)
	decVal = strtoul(decStr.c_str(), NULL, 10);
    }
    */
  int unStart(decEnd);
  if (valStr.size() > unStart) {
    std::string unStr(valStr.substr(unStart));
    for (int i = 0;i < unStr.size();i++)
      unStr[i] = tolower(unStr[i]);
    if (unStr == "s")
      multiplier = 1.0;
    else if (unStr == "ms")
      multiplier = 1.0e-3;
    else if (unStr == "us")
      multiplier = 1.0e-6;
    else if (unStr == "ns")
      multiplier = 1.0e-9;
    else if (unStr == "ps")
      multiplier = 1.0e-12;
    else {
      std::cout << "Invalid engineering unit specification - " << unStr << std::endl;
      return -1;
    }
  }
  //  std::cout << "Timing value = " << mainVal * multiplier << std::endl;
  return ((int)round((mainVal * multiplier) / TG_DRV_DAT_LSB)) & TG_DRV_DAT;
}

GX1DiagTimingRec::GX1DiagTimingRec() : Cosmos::ArrayOfInt(64)
{
  for (int i = 0;i < 64;i++)
    (*this)[i] = TG_DRV_MSK; // Initialize all values to 0, with marker disabled
}

void GX1DiagTimingRec::printMarkers(void) const
{
  for (int i = 0;i < this->size();i++) {
    std::cout << std::hex << "0x" << std::setfill('0') << std::setw(8) << (*this)[i] << std::dec << std::setfill(' ');
    if (i % 8 == 7)
      std::cout << std::endl;
    else
      std::cout << " ";
  }
}

GX1DiagTimingBlk::GX1DiagTimingBlk() : _segments("1-3") // All segments by default
{
}

void GX1DiagTimingBlk::setSegment(const std::string segMask)
{
  _segments = segMask;
}

void GX1DiagTimingBlk::printBlock(void) const
{
  for (int i = 0;i < 64;i++) {
    std::cout << "Channel " << i << std::endl;
    if (i%8 == 0) {
      std::cout << "Period " << std::endl;
      _period.printMarkers();
    }
    _channels[i].printChan();
  }
}

void GX1DiagTimingBlk::setValue(int chan, int ltsa, int tx, int rx, int en, int per)
{
  _channels[chan].setValue(ltsa, tx, rx, en);
  _period[ltsa] = per;
}

const Cosmos::ArrayOfInt &GX1DiagTimingBlk::getMarkerArray(int chan, TimingMarker mrkr) const
{
  return _channels[chan].getMarkerArray(mrkr);
}

void GX1DiagChanRec::printChan(void) const
{
  std::cout << "Drive markers " << std::endl;
  _markers[0].printMarkers();
  std::cout << "Strobe markers " << std::endl;
  _markers[1].printMarkers();
  std::cout << "Enable markers " << std::endl;
  _markers[2].printMarkers();
}

void GX1DiagChanRec::setValue(int ltsa, int tx, int rx, int en)
{
   // Set the marker time value, and enable the marker.  LSB is TG_DRV_DAT_LSB.
  _markers[MrkrDrive][ltsa] = tx;
  _markers[MrkrStrb][ltsa] = rx;
  _markers[MrkrEna][ltsa] = en;
}
