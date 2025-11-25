/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#ifndef RFNH_DDS_H
#define RFNH_DDS_H

#include "nh_io.h"
#include <math.h>

typedef enum{
  AWG,
    SYNTH_REF,
    SYNTH_SRC_LO,
    SYNTH_MEAS_LO,
    SYNTH_DUT_CLK,
    DIG
}RFNH_DDS;

/********************************************************
 * class NH_DDS
 **********************************************************/
class NH_DDS
{
private:

  typedef enum{
    SERIAL_CONFIG  =0x0,
      UPDATE_REG   =0x5,
      RESET        =0x12,
      FTW_BYTE0    =0x1a6,
      FTW_BYTE1    =0x1a7,
      FTW_BYTE2    =0x1a8,
      FTW_BYTE3    =0x1a9,
      FTW_BYTE4    =0x1aa,
      FTW_BYTE5    =0x1ab
      }DDS_REG;
  

#define AWG_REF            1.0e9
#define	SYNTH_REF_REF      1.0e9
#define	SYNTH_SRC_LO_REF   1.0e9
#define	SYNTH_MEAS_LO_REF  1.0e9
#define	SYNTH_DUT_CLK_REF  1.0e9
  //  const double DIG_REF=pow(2,30);
#define DEFAULT_REF        1.0e9
  

public:

  NH_DDS(unsigned slot,RFNH_DDS dds);

  ~NH_DDS();

  void SetDDSFreq( double freq);
  double GetDDSFreq(void){
    return myFreq;
  }
  unsigned GetSlot(void){return mySlot;}
private:
  void WriteDDSReg(DDS_REG reg, unsigned short value);

  unsigned short ReadDDSReg(DDS_REG reg, unsigned short sim_value);
  void WriteDDSDig(DDS_REG reg, unsigned char val);

  unsigned mySlot;
  double myFreq;
  RFNH_DDS myDDS;
};
#endif
