/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RECV_CAL_H
#define RECV_CAL_H
#include "DetectorCalfactor.h"

class RecvCal: public CalSupport
{
#define MAX_NH_CAL_PORTS 8
public:
  RecvCal();
  ~RecvCal();
  
  double GetCalfactor(unsigned port, double frequency, unsigned int key);

#ifdef BOB  
  void ClearTable() {
    calfactor_map.clear();
  };
#endif

private:
  std::map<double, std::map<unsigned int, double> > calfactor_map[MAX_NH_CAL_PORTS];
  
  std::map<double, std::map<unsigned int, double> > if_calfactor_map[MAX_NH_CAL_PORTS];
};
#endif
