////////////////////////////////////////////////////////////////////////////////
// File:        thctl_DcvPmu.cpp
//
// Detailed comments on DcvPmu functions appear in the base class
// (DcvPmu.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#include "thctl_DcvPmu.h"                            // Class definition must be the first #include
#include "XDB/Phoenix/derived/registers/THCTL.h"	 // THCTL register definitions
#include "libdiags/phx_DcvUtil/phx_thctl.h"

#include <iostream>
#include <string.h>
#include <fstream>
#include <math.h>
#include <vector>

using namespace std;
using namespace UTL;


namespace{

  unsigned int _segment=2;


}

using namespace LTXC::THCTL::SEG2::THC;


void  thctl_dcvpmu::writeReg_S0CSR( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_S0CSR_CFGREQ_OFFSET) | TH_DC_S0CSR_CFGREQ_WE;
  systemThctl::WriteRegister(TH_DC_S0CSR, slot, _segment, configData);

}
void  thctl_dcvpmu::writeReg_S1CSR( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_S1CSR_CFGREQ_OFFSET) | TH_DC_S1CSR_CFGREQ_WE;
  systemThctl::WriteRegister(TH_DC_S1CSR, slot, _segment, configData);

}

void  thctl_dcvpmu::writeReg_S2CSR( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_S2CSR_CFGREQ_OFFSET) | TH_DC_S2CSR_CFGREQ_WE;
  systemThctl::WriteRegister(TH_DC_S2CSR, slot, _segment, configData);

}
void  thctl_dcvpmu::writeReg_S3CSR( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_S3CSR_CFGREQ_OFFSET) | TH_DC_S3CSR_CFGREQ_WE;
  systemThctl::WriteRegister(TH_DC_S3CSR, slot, _segment, configData);

}
void  thctl_dcvpmu::writeReg_VSRC( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_VSRC_S_VPOLARITY_OFFSET) | TH_DC_VSRC_S_VPOLARITY_WE;
  systemThctl::WriteRegister(TH_DC_VSRC, slot, _segment, configData);

}
