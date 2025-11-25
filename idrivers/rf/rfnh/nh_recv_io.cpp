/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include "nh_recv_io.h"
#include <string>

extern NightHawkCalTable  * RFNHCAL[];
extern bool RFNHCAL_loaded[];
extern FILE * drvLogFD;

UTL_RFNH_PR_NH_RECV_SRC_DSA *            RFNHRecvSrcDsa             = NULL;
UTL_RFNH_PR_NH_RECV_RX_DSA *             RFNHRecvRXDsa              = NULL;
UTL_RFNH_PR_NH_RECV_IF_DSA *             RFNHRecvIFDsa              = NULL;

extern UTL_RFNH_PR_MEASURE_LEVEL*        RFNHMeasureLevel;

unsigned RECV_IO::regCache[MAX_RECV_REGISTERS];
unsigned RECV_IO::IFdsaCache[8];
unsigned RECV_IO::RXdsaCache[8];
//BOBRecvCal * RECV_IO::myRecvCal=NULL;
bool RECV_IO::recvCalFactorsLoaded=false;
bool RECV_IO::enableDelay=false;
bool RECV_IO::logCalData=false;
FILE * RECV_IO::RFNHCalLogFD=NULL;

/********************************************************
 * RECV_IO::isCalFileLoaded
*******************************************************/
bool RECV_IO::isCalFileLoaded(unsigned slot ){
  unsigned brick = SLOT_TO_BRICK(slot);
  if(brick==0)
    return false;
  if(using_sim)
    return true;

  return RFNHCAL_loaded[brick-1];
}
void RECV_IO::EnableLogCalData(bool enable){
  logCalData=enable;
}
void RECV_IO::StartTest(void){
  if(logCalData && RFNHCalLogFD){
    fprintf(RFNHCalLogFD,"\n\nRECV:     *************************New Test ************************************** \n");
    fprintf(RFNHCalLogFD,"port RFfreq       IFfreq       path   level   nomGain tot_atten  ifDSA   rxDSA   rxCalf   ifCalf\n");
  }
} 
void RECV_IO::EndTest(void){
  if(logCalData && RFNHCalLogFD){
    fflush(RFNHCalLogFD);
  }
} 

/********************************************************
 * RECV_IO::MakeRxKey
 *******************************************************/
unsigned int RECV_IO::MakeRxKey(unsigned port, GainPath path, double rxdsavalue){
  unsigned brick=PORT_TO_BRICK(port);
  unsigned chan=PORT_TO_CHAN(port);

  if(!brick || !chan)
    return NH_BAD_KEY;

  //OK to call this even if cal file not loaded
  unsigned int key =  RFNHCAL[brick-1]->Receiver[chan-1].MakeRxKey(path,rxdsavalue);
  if(logCalData && drvLogFD )
    fprintf(drvLogFD,"RECV_IO::MakeRxKey key=0x%x chan=%d path=%d rxdsavalue=%f\n",key,chan,path,rxdsavalue);
  return key;
}

/********************************************************
 * RECV_IO::MakeIfKey
 *******************************************************/
unsigned int RECV_IO::MakeIfKey(unsigned port, double ifdsavalue){
  unsigned brick=PORT_TO_BRICK(port);
  unsigned chan=PORT_TO_CHAN(port);

  if(!brick || !chan)
    return NH_BAD_KEY;

  unsigned int key=  RFNHCAL[brick-1]->Receiver[chan-1].MakeIfKey(ifdsavalue);

  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"RECV_IO::MakeIfKey key=0x%x chan=%d ifdsavalue=%f\n",key,chan,ifdsavalue);
  return key;
}

/********************************************************
 * RECV_IO::GetCalfactor
 *******************************************************/
double RECV_IO::GetCalfactor(unsigned slot, unsigned port, double frequency, unsigned int key, int& statusCode){
  unsigned brick=PORT_TO_BRICK(port);
  unsigned chan=PORT_TO_CHAN(port);

  if(!brick || !chan)
    return NH_BAD_CAL_FACTOR_D;
  if(using_sim)
    return NH_DEFAULT_RECV_CAL_FACTOR;

  if(!RFNHCAL_loaded[brick-1])
    return NH_BAD_CAL_FACTOR_D;

  double factor =  RFNHCAL[brick-1]->Receiver[chan-1].GetCalfactor(frequency,key, statusCode);
  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"    RECV_IO::GetCalfactor factor=%f chan=%d freq=%f key=0x%x\n\n",factor, chan, frequency, key);
  return factor;
}

/********************************************************
 * RECV_IO::GetIfCalfactor
 *******************************************************/
double RECV_IO::GetIfCalfactor(unsigned slot, unsigned port, unsigned int key){
  unsigned brick=PORT_TO_BRICK(port);
  unsigned chan=PORT_TO_CHAN(port);

  if(!brick || !chan)
    return NH_BAD_CAL_FACTOR_D;
  if(using_sim)
    return NH_DEFAULT_SRC_FE_CAL_FACTOR;

  if(!RFNHCAL_loaded[brick-1])
    return NH_BAD_CAL_FACTOR_D;

  double factor =  RFNHCAL[brick-1]->Receiver[chan-1].GetIfCalfactor(key);
  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"    RECV_IO::GetIfCalfactor factor=%f chan=%d  key=0x%x\n\n",factor, chan,  key);
  return factor;
}

IfResponse* RECV_IO::GetIf200MHzResponsePointer(unsigned slot, unsigned port, const double frequency)
{
  IfResponse* ifResponse;
  unsigned brick=PORT_TO_BRICK(port);
  unsigned chan=PORT_TO_CHAN(port);

  if(!brick || !chan)
    return NULL;

  if(!RFNHCAL_loaded[brick-1])
    return NULL;

  ifResponse =  RFNHCAL[brick-1]->Receiver[chan-1].GetIf200MHzResponsePointer(frequency);
  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"    RECV_IO::GetIf200MHzResponsePointer chan=%d freq=%f \n\n", chan, frequency);
  return ifResponse;

}

IfResponse* RECV_IO::GetIf65MHzResponsePointer(unsigned slot, unsigned port, const double frequency)
{
  IfResponse* ifResponse;
  unsigned brick=PORT_TO_BRICK(port);
  unsigned chan=PORT_TO_CHAN(port);

  if(!brick || !chan)
    return NULL;

  if(!RFNHCAL_loaded[brick-1])
    return NULL;

  ifResponse =  RFNHCAL[brick-1]->Receiver[chan-1].GetIf65MHzResponsePointer(frequency);
  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"    RECV_IO::GetIf65MHzResponsePointer  chan=%d freq=%f \n\n", chan, frequency);
  return ifResponse;

}
/*
int RECV_IO::GetCalfactor(unsigned slot, unsigned port, const double &frequency,  double &calfactor)
{
  int returnValue;
  unsigned brick=PORT_TO_BRICK(port);
  unsigned chan=PORT_TO_CHAN(port);

  if(!brick || !chan)
    return NH_BAD_CAL_FACTOR_I;

  if(!RFNHCAL_loaded[brick-1])
    return NH_BAD_CAL_FACTOR_I;

  returnValue = RFNHCAL[brick-1]->Receiver[chan-1].GetCalfactor(frequency, calfactor);
  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"    RECV_IO::GetCalfactor  chan=%d freq=%f key=0x%lx\n\n", chan, frequency);

  return returnValue;

}
*/

/************************************************************
 *RECV_IO:: LogCalData
 ***********************************************************/
void RECV_IO::LogCalData(unsigned port, double RFfrequency, double IFfrequency, GainPath gpath, double level,  double nomGain, 
			 double total_atten ,double ifDSA, double rxDSA, double rxCalf, double ifCalf){

  std::string path;
  switch (gpath){
  case NH_GAIN_GAIN:
    path.assign("G_G");
    break;
  case NH_THRU_GAIN:
    path.assign("T_G");
    break;
  case NH_GAIN_THRU:
    path.assign("G_T");
    break;
  case NH_THRU_THRU:
    path.assign("T_T");
    break;
  }

  if(logCalData && RFNHCalLogFD)
  {
	fprintf(RFNHCalLogFD,"%d    %7.2fMhz   %7.2fMhz    %s %7.2f %7.2f %7.2f     %7.2f %7.2f %7.2f %7.2f \n",
	    port,       RFfrequency/1000000,    IFfrequency/1000000, path.c_str(),    level,  nomGain, total_atten ,ifDSA, rxDSA, rxCalf, ifCalf);
  }
}
/********************************************************
 * RECV_IO::DiagWrite
 *******************************************************/
void RECV_IO::DiagWrite(unsigned slot, unsigned reg, unsigned value){
   WriteRecvCpld(slot,(RECV_CPLD_REGISTER) reg,value);
}
unsigned RECV_IO::DiagRead(unsigned slot, unsigned reg){
   if(reg>=MAX_RECV_REGISTERS)
     return 0xffffffff;;
  return ReadRecvCpld(slot, (RECV_CPLD_REGISTER) reg,reg);
}
/********************************************
 * RECV_IO::WriteRecvCpld
 *******************************************/
void RECV_IO::EnableDelay(bool enable){
  enableDelay=enable;
}
void RECV_IO::WriteRecvCpld(unsigned slot,RECV_CPLD_REGISTER  reg, unsigned Dout,bool log){
  if (log)
    logStatus("    IO::WriteRecvCpld  reg=0x%04x data=0x%04x",reg,Dout);
  //printf("    IO::WriteRecvCpld  reg=0x%04x data=0x%04x\n",reg,Dout);
  regCache[reg]=Dout;
  
  WriteFPGARegister(slot,FPGA_MEAS_DIN,(unsigned)((reg<<16)+(Dout & 0xffff)),enableDelay);
}
/**********************************************
 * RECV_IO::ReadRecvCpld
 ***********************************************/
unsigned RECV_IO::ReadRecvCpld(unsigned slot, RECV_CPLD_REGISTER reg,unsigned simData,bool log){
  unsigned value;

  WriteFPGARegister(slot,FPGA_MEAS_DIN,(unsigned)((reg|0x20)<<16),enableDelay);
#ifdef BOB_OBSOLETE
  //#ifdef BOB //Temp remove after "Push Back" change to FPGA
  struct timespec start,end;
  clock_gettime(CLOCK_MONOTONIC, &start);
  do{
    clock_gettime(CLOCK_MONOTONIC, &end);
  }while((end.tv_nsec-start.tv_nsec)<100);
  //#endif
#endif
  value=ReadFPGARegister(slot,FPGA_MEAS_DOUT,regCache[reg]);

  if (log)
    logStatus("    IO:ReadRecvCpld  reg=0x%04x data=0x%04x",reg,value);
  return value;
}
/***************************************************
 * RECV_IO::Initialize
 ***************************************************/
void RECV_IO::Initialize(unsigned slot, bool pwrUp){
  logStatus("IN:  RECV_IO::Initialize myRecvCal=0x&08x",0);//BOBmyRecvCal);

  if(pwrUp)
  {
    WriteFPGARegister(slot,FPGA_MEAS_CLK_WAIT_REG,(unsigned)RFNH_FPGA_CLK_WAIT_VALUE);

    WriteRecvCpld(slot,ENABLE, 0xfc0); //Turn on LAN's
	if (logCalData)
	{
		  RFNHCalLogFD=fopen("/tmp/RFNHRecvCal.Log", "w"); 
		  if(RFNHCalLogFD)
			  fprintf(RFNHCalLogFD,"IN: RFNH_HARDWARE::Initialize pwrup=%d\n",pwrUp);
	}
  }

  for(unsigned chan=1; chan<5; chan++){
    SetRecvPath(slot, RECV_ISOL, DISC_ISOL, FE_ISOL, IF_ISOL,chan);
    SetRecvDsa(slot, SRC_DSA, chan, 31.75);
    SetRecvDsa(slot, IF_DSA, chan, 31.75);
    SetRecvDsa(slot, RX_DSA, chan, 31.75);

  }
}
/******************************************************
 * RECV_IO::GetAdc
 *******************************************************/
unsigned RECV_IO::GetAdc(unsigned slot,RFNHRecvAdcS sel,unsigned port, unsigned average){
  unsigned adcMuxSel;
  unsigned extMuxSel=0;

  static bool firstPassBrick1=true;
  static bool firstPassBrick2=true;
  unsigned thisBrick=0;
  unsigned value=0, readback=0;
  unsigned simData=0xC000+(sel.GetScalarValue()*4000+(1000*port));

  if(slot == GetNHBrickSlot(1))
     thisBrick=1;
  else if(slot == GetNHBrickSlot(2))
    thisBrick=2;


  if(sel==RMS)
    adcMuxSel=port-1;  //Select VMSport
  else if(sel==VTEMP){
    switch(port)
      {
    case 1:
      adcMuxSel=4;
      break;
    case 2:
      return 0;//No temp sens for chan 2
      break;
    case 3:
      adcMuxSel=6;
      break;
    case 4:
      adcMuxSel=5;
      break;
    default:
      return 0;
      break;

      }
  }else{
    adcMuxSel=7;   //Select ExternalMux

    /***************************
     * Ext mux settings
     *
     *     0 = P7V_IF_MON Port1
     *     1 = P5V_LNA_MON Port1
     *     2 = P7V_IF_MON Port2
     *     3 = P5V_LNA_MON Port2
     *     4 = P7V_IF_MON Port3
     *     5 = P5V_LNA_MON Port3
     *     6 = P7V_IF_MON Port4
     *     7 = P5V_LNA_MON Port4
     *****************************/
    
    extMuxSel=(port-1)<<1;  //Result = 0, 2, 4, 6
    if(sel == P5V)
      extMuxSel+=1;         //Result = 1, 3, 5, 7
  }
  logStatus("IN:  RECV_IO::GetAdc adcMuxSel=%d extMuxSel=%d",adcMuxSel,extMuxSel);


  WriteRecvCpld(slot, ADC_SELECT, adcMuxSel +(extMuxSel<<4));

  if( ( (thisBrick == 1) && firstPassBrick1) ||  ((thisBrick==2) &&firstPassBrick2))
    msecWait(200); 
  else
    usecWait(100);   
 
  for(unsigned j=0; j<average; j++)
    {
      WriteRecvCpld(slot, ADC_START,0);  //Start Conversion
      usecWait(10);  //Wait for FPGA to read back result over serial line
      for(int i=0; i<100; i++)//Should never exceed this loop
	{
	  readback=ReadRecvCpld(slot, ADC_READ, simData);
	  if((readback&0xC000) == 0xc000)
	    break ;
	}
      value+=readback & 0x3fff;
    }
  if(thisBrick == 1) 
    firstPassBrick1=false;
  if(thisBrick == 2) 
    firstPassBrick2=false;
  
  return (value/average);
}
/**************************************************
 * RECV_IO::DiagSetRecvDsa (double)
 *************************************************/
void RECV_IO::DiagSetRecvDsa(unsigned slot, RFNHRecvDsaS sel, unsigned port, unsigned value){

  SetRecvDsa(slot,sel,port,value);
}
/**************************************************
 * RECV_IO::SetRecvDsa (double)
 *************************************************/
void RECV_IO::SetRecvDsa(unsigned slot, RFNHRecvDsaS sel, unsigned port, double  value){
  value=value<0 ? 0.0 : value>31.75 ? 31.75 : value;
  unsigned val= (unsigned)(round(value*4.0));

  switch(sel)
    {
    case RX_DSA:
      if(NULL != RFNHRecvRXDsa) RFNHRecvRXDsa->SetCache(port - 1,value);
      break;
    case IF_DSA:
      if(NULL != RFNHRecvIFDsa) RFNHRecvIFDsa->SetCache(port - 1,value);
      break;
    case SRC_DSA:
      if(NULL != RFNHRecvSrcDsa) RFNHRecvSrcDsa->SetCache(port - 1,value);
      break;
    }
  SetRecvDsa(slot, sel, port, val);
}
/**************************************************
 * RECV_IO::GetRecvDsa 
 *************************************************/
double RECV_IO::GetRecvDsa(unsigned slot, RFNHRecvDsaS sel, unsigned port){
  double cache;
  switch(sel)
    {
    case RX_DSA:
      //return RXdsaCache[port-1];
      cache=RFNHRecvRXDsa->GetCache(port - 1);
      break;
    case IF_DSA:
      //return IFdsaCache[port-1];
      cache=RFNHRecvIFDsa->GetCache(port - 1);
      break;
    case SRC_DSA:
      //      return 0;
      cache=RFNHRecvSrcDsa->GetCache(port - 1);
      break;
    }
  return cache;
}
/**************************************************
 * RECV_IO::SetRecvDsa (unsigned
 *************************************************/
void RECV_IO::SetRecvDsa(unsigned slot, RFNHRecvDsaS sel, unsigned port, unsigned value){
  logStatus("IN: RECV_IO::SetRecvDsa sel=%d port=%d value=%d",sel.GetScalarValue(),port,value);

  unsigned latchEnable;
  switch(sel)
    {
    case RX_DSA:
      latchEnable=4;
      break;
    case IF_DSA:
      latchEnable=1;
      break;
    case SRC_DSA:
      latchEnable=2;
      break;
    }
  latchEnable<<=(port -1)*3;
  WriteRecvCpld(slot,DSA_LATCH,latchEnable);
  WriteRecvCpld(slot,DSA_DATA, value&0x7f);
}
/*****************************************************
 *  RECV_IO::SetRecvPath
 ****************************************************/
void RECV_IO::SetRecvPath(unsigned slot, RFNHRecvGainS gain, RFNHRecvDiscS disc,RFNHRecvFEPathS fePath, RFNHRecvIFFilterS ifFilter, unsigned port ){

  unsigned Gain;
  unsigned Disc;
  unsigned Filter;
  unsigned Fe;

  switch(gain)
    {
    case RECV_THRU_THRU:
      Gain=THRU_THRU;
      break;
    case RECV_GAIN_THRU:
      Gain=GAIN_THRU;
      break;
    case RECV_THRU_GAIN:
      Gain=THRU_GAIN;
      break;
    case RECV_GAIN_GAIN:
      Gain=GAIN_GAIN;
      break;
    case RECV_ISOL:
      Gain=GAIN_ISOLATION;
      break;
    default:
      Gain=0;
      break;
    };
  switch(disc)
    {
    case DISC_NO_FILTER:
      Disc=NO_FILTER;
      break;
    case DISC_HPF_1_6_GHZ:
      Disc=HPF_1_6_GHZ;
      break;
    case DISC_HPF_3_1_GHZ:
      Disc=HPF_3_1_GHZ;
      break;
    case DISC_ISOL:
      Disc=DISC_ISOLATION;
      break;
    };

  switch(ifFilter)
    {
    case IF_LPF_65_MHZ:
      Filter = LPF_65_MHZ;
      break;
    case IF_LPF_200_MHZ:
      Filter = LPF_200_MHZ;
      break;
    case IF_ISOL:
      Filter = IF_ISOLOLATION;
      break;
    };

  switch(fePath)
    {
    case FE_SOURCE:
      Fe = SOURCE;
      break;
    case FE_RECV:
      Fe = RECV;
      break;
    case FE_LOOPBACK:
      Fe = LOOPBACK;
      break;
    case FE_ISOL:
      Fe = FE_ISOLATION;
      break;
    };
  unsigned fe=(unsigned)fePath;;
  RECV_CPLD_REGISTER reg=(RECV_CPLD_REGISTER)((unsigned)(PORT1_PATH) + port-1);

  logStatus("IN: RECV_IO::SetRecvPath slot=%d gain=%d disc=%d fepath=%d ifFilter=%d port=%d:   reg=0x%02x value=0x%04x",slot,
	    gain.GetScalarValue(),disc.GetScalarValue(),fePath.GetScalarValue(),ifFilter.GetScalarValue(),port, reg,(unsigned)(Gain+Disc+Fe+Filter));

  WriteRecvCpld(slot,(RECV_CPLD_REGISTER)reg, Gain+Disc+Fe+Filter);

}
/**********************************************************
 * RECV_IO::DumpRecvSetup
 **********************************************************/
void RECV_IO::DumpRecvSetup(unsigned slot){
  unsigned temp;
  float dsa;
  
  printf("RECEIVE PATH: \n");
  printf("          IF_FILTER    DISC       FE          GAIN        IF_DSA    RX_DSA      MAX_LEVEL\n");
  printf("          ---------    ---------  ---------   ---------   -------   -------     --------\n");
  for(unsigned chan=1; chan <5; chan++){
    temp=ReadRecvCpld(slot,(RECV_CPLD_REGISTER)(0x10+chan),0);
    if(temp & 0x4000)
      printf("chan: %d   200MHZ LPF",chan);
    else
      printf("chan: %d   65MHZ LPF ",chan);
    
    if((temp & 0x0500) == 0x0500)
      printf("  3.1GHz HPF");
    else if((temp & 0x0500) == 0x0100)
      printf("  1.6GHz HPF");
    else
      printf("  NO_FILTER ");
    
    if((temp & 0x15) == 0x11)
      printf("  **SOURCE ");
    else if((temp & 0x15) == 0x5)
      printf("  **RECEIVE");
    else if((temp & 0x15) == 0x10)
      printf("  LOOPBACK ");
    else
      printf("  ISOLATION");
    
    if((temp & 0x1040) ==0)
      printf("   THRU_THRU");
    else if((temp & 0x1040) ==0x0040)
      printf("   GAIN_THRU");
    else if((temp & 0x1040) ==0x1000)
      printf("   THRU_GAIN");
    else if((temp & 0x1040) ==0x1040)
      printf("   GAIN_GAIN");
    else
      printf("   UNKNOWN  ");
    
    dsa=GetRecvDsa(slot,IF_DSA ,chan);
    printf("   %5.2fdb ",dsa);
   
    dsa=GetRecvDsa(slot,RX_DSA ,chan);
    printf("  %5.2fdb",dsa);

    if((temp & 0x15) == 0x5)
      printf("     %5.2fdb\n",RFNHMeasureLevel->GetCache(chan - 1));
    else
      printf("\n");
  }
}/*****************************************************
  * RECV_IO::SetTermination
  ******************************************************/
void RECV_IO::SetTermination(unsigned slot, unsigned chan){
    SetRecvPath(slot, RECV_ISOL, DISC_ISOL, FE_ISOL, IF_ISOL,chan);
    SetRecvDsa(slot, SRC_DSA, chan, 31.75);
    SetRecvDsa(slot, IF_DSA, chan, 31.75);
    SetRecvDsa(slot, RX_DSA, chan, 31.75);
}




