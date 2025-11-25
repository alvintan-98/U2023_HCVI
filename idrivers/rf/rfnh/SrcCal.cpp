/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include <stdio.h>
#include "SrcCal.h"

extern  int  using_sim;

//For the source
SrcCal::SrcCal(){
  calfactor_map.clear();
  dsa3table.resize(5); //4 ports;
  srcCalfactorsLoaded =false;
}
SrcCal::~SrcCal(){
    calfactor_map.clear();
    dsa3table.clear();
}

