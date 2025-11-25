/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include <stdio.h>
#include "RecvCal.h"

extern  int  using_sim;


RecvCal::RecvCal()
{
  for(int i=0; i<MAX_NH_CAL_PORTS;i++){
    calfactor_map[i].clear();
    if_calfactor_map[i].clear();
  }
}
RecvCal::~RecvCal()
{
  for(int i=0; i<MAX_NH_CAL_PORTS;i++){
    calfactor_map[i].clear();
    if_calfactor_map[i].clear();
  }
}
