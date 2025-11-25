/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef SRC_CAL_H
#define SRC_CAL_H
#include "DetectorCalfactor.h"
#include <vector>
#include <map>
#include <algorithm>

// enum GainPath {NH_GAIN_GAIN=3, NH_THRU_GAIN=2, NH_GAIN_THRU=1, NH_THRU_THRU=0};

class SrcCal:public CalSupport
{
public:
  SrcCal();
  ~SrcCal();

  void  LoadCalfactors();
  bool isCalFileLoaded(void){return srcCalfactorsLoaded;}
private:
  SourceCaltable srccaltable;
  bool srcCalfactorsLoaded;
  unsigned int MakeKey(GainPath path, double  dsavalue, bool ifcalfactor);
  std::map<double, std::map<unsigned int, double> > calfactor_map;
  std::vector<Dsa3Caltable> dsa3table;    //across ports
};

#endif
