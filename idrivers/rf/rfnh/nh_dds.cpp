/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "nh_dds.h"


/*********************************
 * NH_DDS::NH_DDS
 *********************************/
NH_DDS::NH_DDS(unsigned slot,RFNH_DDS dds ){
  mySlot=slot;
  myDDS=dds;
  if(myDDS==AWG)
    WriteDDSReg(RESET,1);
  myFreq=0;
}

/*********************************
 * NH_DDS::SetDDSFreq
 *
 *  FTW=round(2^48(freq/ref))
 *********************************/
void NH_DDS::SetDDSFreq( double freq){
  double ref, ftw;
  uint64_t ftwHex;

  if(myFreq==freq)
    return;
  switch(myDDS){
  case AWG:
    ref=AWG_REF;
    break;
  case SYNTH_REF:
    ref=SYNTH_REF_REF;
    break;
  case SYNTH_SRC_LO:
    ref=SYNTH_SRC_LO_REF;
    break;
  case SYNTH_MEAS_LO:
    ref=SYNTH_MEAS_LO_REF;
    break;
  case SYNTH_DUT_CLK:
    ref=SYNTH_DUT_CLK_REF;
    break;
  case DIG:
    ref=pow(2,30);//DIG_REF;
    break;
  default:
    ref=DEFAULT_REF;
    break;
  }
  
  myFreq=freq;
  ftw=round(pow(2,48)*freq/ref);
  ftwHex=static_cast<uint64_t>(ftw);



  if(myDDS==AWG){
    WriteDDSReg(FTW_BYTE0,ftwHex & 0xff);
    WriteDDSReg(FTW_BYTE1,(ftwHex & 0xff00)>>8);
    WriteDDSReg(FTW_BYTE2,(ftwHex & 0xff0000)>>16);
    WriteDDSReg(FTW_BYTE3,(ftwHex & 0xff000000)>>24);
    ftwHex=ftwHex>>32;
    WriteDDSReg(FTW_BYTE4,ftwHex & 0xff);
    WriteDDSReg(FTW_BYTE5,(ftwHex & 0xff00)>>8);
    
    WriteDDSReg(UPDATE_REG,1);
  }else if(myDDS==DIG){
    uint64_t ftwMsb=ftwHex>>32;
    logStatus("DDS= 0x%04x 0x%02x 0x%02x 0x%02x 0x%02x ",
	      (ftwMsb & 0xffff),
	      (ftwHex  & 0xff000000)>>24,
	      (ftwHex & 0xff0000)>>16,
	      (ftwHex & 0xff00)>>8,
	      ftwHex & 0xff);
    //Set burst mode and AD9912 address of 0x1ab(msb of FFTW)
    //Reg 0xd is CPLD reg address for data to AD9912
    //Reg 0xc is CPLD reg address to cause byte to be written to AD9912
    WriteDDSDig(FTW_BYTE0,ftwHex & 0xff);
    WriteDDSDig(FTW_BYTE1,(ftwHex & 0xff00)>>8);
    WriteDDSDig(FTW_BYTE2,(ftwHex & 0xff0000)>>16);
    WriteDDSDig(FTW_BYTE3,(ftwHex & 0xff000000)>>24);
    ftwHex=ftwHex>>32;
    WriteDDSDig(FTW_BYTE4,ftwHex & 0xff);
    WriteDDSDig(FTW_BYTE5,(ftwHex & 0xff00)>>8);
    
    WriteDDSDig(UPDATE_REG,1);
  }
  struct timespec slp;
  slp.tv_sec=0;
  slp.tv_nsec=10000000;//10ms
  nanosleep(&slp,NULL);
}

/*********************************
 * NH_DDS::WriteDDS
 *********************************/
void NH_DDS::WriteDDSReg(DDS_REG reg, unsigned short value){
  if(myDDS==AWG){
    WriteFPGARegister(mySlot,FPGA_DAC0_DDS_DIN, (unsigned)(reg)  );;
    WriteFPGARegister(mySlot,FPGA_DAC0_DDS_DOUT, (unsigned)(value<<8)  );
  }
}


/*********************************
 * NH_DDS::ReadDD
 *********************************/
unsigned short NH_DDS::ReadDDSReg(DDS_REG reg, unsigned short sim_value){
  return 0;
}

/*********************************
 * NH_DDS::
 *********************************/
//NH_DDS::

void NH_DDS::WriteDDSDig(DDS_REG reg, unsigned char val){
  bool log=false;

  logStatus("IN NH_DDS::WriteDDSDig reg=0x%03x val=0x%02x",reg,val);

  WriteFPGARegister(mySlot,FPGA_DIG_DIN,(unsigned)((0xd<<16)+((reg & 0x1f00)>>8)));
  WriteFPGARegister(mySlot,FPGA_DIG_DIN,(unsigned)((0xc<<16)+0x4));
  WriteFPGARegister(mySlot,FPGA_DIG_DIN,(unsigned)((0xd<<16)+(reg & 0xff)));
  WriteFPGARegister(mySlot,FPGA_DIG_DIN,(unsigned)((0xc<<16)+0x4));
  WriteFPGARegister(mySlot,FPGA_DIG_DIN,(unsigned)((0xd<<16)+val));
  WriteFPGARegister(mySlot,FPGA_DIG_DIN,(unsigned)((0xc<<16)+0x6));
}




