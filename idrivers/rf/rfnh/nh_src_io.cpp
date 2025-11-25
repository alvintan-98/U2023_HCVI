/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include "nh_src_io.h"
#include "nh_recv_io.h"


extern NightHawkCalTable  * RFNHCAL[];
extern bool RFNHCAL_loaded[];
extern FILE * drvLogFD;


UTL_RFNH_PR_NH_SRC_DSA_ONE *             RFNHSrcDsa1                = NULL;
UTL_RFNH_PR_NH_SRC_DSA_TWO *             RFNHSrcDsa2                = NULL;


int SRC_IO::SrcModuleVersion_Brick1=-1;
int SRC_IO::SrcModuleVersion_Brick2=-1;
bool SRC_IO::enableDelay=false;
bool SRC_IO::debugLog=false;
unsigned SRC_IO::regCache[MAX_SRC_REGISTERS];


SRC_IO::NH_SOURCE_PATH_BITS SRC_IO::pathBits[SRC_PATH_NUM]={THRU_THRU,
							    GAIN_THRU,
							    THRU_GAIN_LF,
							    THRU_GAIN_HF,
							    GAIN_GAIN_LF,
							    GAIN_GAIN_HF,
							    ISOL,
							    ISOL};

//Following table is used on Version 2 of the source module
SRC_IO::NH_SOURCE_PATH_BITS SRC_IO::V2pathBits[SRC_PATH_NUM]={V2_THRU_THRU,
							    V2_GAIN_THRU,
							    V2_THRU_GAIN_LF,
							    V2_THRU_GAIN_HF,
							    V2_GAIN_GAIN_LF,
							    V2_GAIN_GAIN_HF,
							    V2_ISOL,
							    V2_ISOL};

float SRC_IO::DSAOneCache[RFNH_BRICKS];
float SRC_IO::DSATwoCache[RFNH_BRICKS];
float SRC_IO::DSAOutCache[RFNH_MAX_PORTS];
bool  SRC_IO::logCalData=false;
FILE * SRC_IO::RFNHCalLogFD=NULL;

//BOBSrcCal * SRC_IO::mySrcCal=NULL;

/*********************************************
 * SRC_IO misc functions
 ********************************************/
void SRC_IO::EnableLog(bool enable){
  debugLog=enable;
}
void SRC_IO::EnableLogCalData(bool enable){
  logCalData=enable;
}
void SRC_IO::StartTest(void){
  if(logCalData && RFNHCalLogFD){
    fprintf(RFNHCalLogFD,"SOURCE SETUP    ***********************New Test *************************************8\n");
    fprintf(RFNHCalLogFD,"                                                              <--attenToUse------->                                           <--------------------ModCalFactors--------------->\n");                            
    fprintf(RFNHCalLogFD,"Port Path                   Max              total   maxpout  for     for      for                          <----DcNull--->                           <---------ByPass--------->\n");                            
    fprintf(RFNHCalLogFD,"        Freq(Mhz)  Level   Pout    calf      Atten     dsa    dsa1    dsa2     dsa3   dsa1    dsa2    dsa3     I       Q      Imbal   PhaseEr iqSkew     Imbal   PhaseEr iqSkew \n");
  }
} 

void SRC_IO::LogCalFactors(unsigned port, GainPath gpath,double freq, double level, double maxPout, double calf, double totalAtten,double maxpoutdsa, 
			   double attenToUse, double attenToUse2, double outputdsa, double dsa1val, double dsa2val, double dsa3val ){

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
  if(logCalData && RFNHCalLogFD){
    fprintf(RFNHCalLogFD,"%d   %s %7.2f  %7.2f  %7.2f %7.2f  %7.2f  %6.2f   %6.2f  %6.2f  %6.2f %6.2f  %6.2f   %6.2f ",
	    port, path.c_str(),freq, level, maxPout, calf, totalAtten, maxpoutdsa, attenToUse,attenToUse2, outputdsa,dsa1val, dsa2val, dsa3val);
  }
}
void SRC_IO::EndTest(void){
  if(RFNHCalLogFD)
    fflush(RFNHCalLogFD);
}

/********************************************************
 * SRC_IO::cal functions
 *
 *  Cal factors get loaded during UTL_DRIVER_EVENT_PROGRAM_POST_LOAD.
 *  During unit_test, this apparently does not get called.
 *  The result is NighthawkCalfileTable  does not get created so calls to functions that
 *  use it crash.Added test for mySrcCal
 *******************************************************/

/****************************************************
 * SRC_IO::isCalFileLoad
 ***************************************************/
bool SRC_IO::isCalFileLoaded(unsigned slot){
  unsigned brick = SLOT_TO_BRICK(slot);

  if(!brick)
    return false;
  if(using_sim)
    return true;
  return RFNHCAL_loaded[brick-1];
}
/*****************************************
 *  SRC_IO::MakeRangeKey
 *****************************************/
unsigned int  SRC_IO::MakeRangeKey( unsigned slot, GainPath path,double dsa1value, double dsa2value){
  unsigned brick = SLOT_TO_BRICK(slot);

  if(!brick)
    return NH_BAD_KEY;
  //OK to call this even if cal file not loaded
  unsigned int key=RFNHCAL[brick-1]->Source.MakeRangeKey(path, dsa1value,dsa2value);
  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"SRC_IO::MakeRangeKey key=0x%x brick=%d gPath=%d dsa1value=%f dsa2value=%f\n",key,brick,path,dsa1value,dsa2value);
  return key;
}
/*******************************************
 * SRC_IO::GetCalfactor
 ******************************************/
double SRC_IO::GetCalfactor(unsigned slot, double frequency, unsigned int range_key, int& statusCode){
  unsigned brick = SLOT_TO_BRICK(slot);

  if(brick==0)
    return NH_BAD_CAL_FACTOR_D;
  if(using_sim)
    return NH_DEFAULT_SRC_CAL_FACTOR;

  if(!RFNHCAL_loaded[brick-1])
    return NH_BAD_CAL_FACTOR_D;

  double CalFactor=RFNHCAL[brick-1]->Source.GetCalfactor(frequency,range_key, statusCode);
  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"    SRC_IO::GetCalFactor factor=%f frequency=%f key=0x%x\n\n",CalFactor, frequency, range_key);
  return CalFactor;
}
/*************************************************
 * SRC_IO::GetFeDsaCalfactor
 ************************************************/
unsigned SRC_IO::GetFeDsaCalfactor(unsigned slot, unsigned portnum, double freq, double dbmval, int& statusCode){
  unsigned brick = SLOT_TO_BRICK(slot);
  unsigned chan = PORT_TO_CHAN(portnum);

  if(!brick || !chan)
    return NH_BAD_CAL_FACTOR_U;
  if(using_sim)
    return NH_DEFAULT_SRC_FE_CAL_FACTOR;

  if(!RFNHCAL_loaded[brick-1])
    return NH_BAD_CAL_FACTOR_U;

  unsigned FeCalFactor=RFNHCAL[brick-1]->Source.GetFeDsaCalfactor(chan,  freq,  dbmval, statusCode);
  if(logCalData && drvLogFD)
    fprintf(drvLogFD,"SRC_IO::GetFeDsaCalfactor FECalFactor=0x%08x chan=%d freq=%f dbmval=%f\n",FeCalFactor, chan-1, freq, dbmval);
  return FeCalFactor;
}
/****************************************** 
  * SRC_IO::GetAwgDcNullValue
  *******************************************/
DcNull SRC_IO::GetAwgDcNullValue(unsigned slot, double freq, bool bypass50MhzModFilter, int& statusCode){
  unsigned brick = SLOT_TO_BRICK(slot);
  DcNull sim, err, rVal;

  err.inull = NH_BAD_CAL_FACTOR_D;
  err.qnull = NH_BAD_CAL_FACTOR_D;

  sim.inull=0.0;
  sim.qnull=0.0;

  if(brick == 0)
    return err;

  if(using_sim)
    return sim;

  if(!RFNHCAL_loaded[brick-1])
    return err;

  rVal=RFNHCAL[brick-1]->Mod.GetDcNull(freq,bypass50MhzModFilter, statusCode );
  if(logCalData && RFNHCalLogFD)
    fprintf(RFNHCalLogFD," %7.4f %7.4f",rVal.inull, rVal.qnull);
  return rVal;

}
/*********************************************************
 * SRC_IO::GetLjcCalfactors
 *********************************************************/
LjcCalfactor SRC_IO::GetLjcCalfactors(unsigned slot, double freq){
  unsigned brick = SLOT_TO_BRICK(slot);
  LjcCalfactor sim, err, rVal;
  
  sim.slope = NH_BAD_CAL_FACTOR_D;
  sim.intercept = NH_BAD_CAL_FACTOR_D;
  
  sim.slope=0.0;
  sim.intercept=0.0;
  
  if(brick == 0)
    return err;

  if(using_sim)
    return sim;

  if(!RFNHCAL_loaded[brick-1])
    return err;

  RFNHCAL[brick-1]->GetLjcCalfactor(freq, rVal );
  if(logCalData && RFNHCalLogFD){
    fprintf(RFNHCalLogFD," slope: %7.4f intercept: %7.4f\n",rVal.slope, rVal.intercept );
  }
  return rVal;
}


 /********************************************************
 * SRC_IO::GetModCalfactors
 *******************************************************/
ModCalfactor SRC_IO::GetModCalfactors(unsigned slot, double freq, int& statusCode){
  unsigned brick = SLOT_TO_BRICK(slot);
  ModCalfactor rVal, err,sim;

  err.gainImbalance        = NH_BAD_CAL_FACTOR_D;
  err.quadPhaseError       = NH_BAD_CAL_FACTOR_D;
  err.iqSkew               = NH_BAD_CAL_FACTOR_D;
  err.gainImbalanceBypass  = NH_BAD_CAL_FACTOR_D;
  err.quadPhaseErrorBypass = NH_BAD_CAL_FACTOR_D;
  err.iqSkewBypass         = NH_BAD_CAL_FACTOR_D;
  
  sim.gainImbalance        = 1.0;
  sim.quadPhaseError       = 0.0;
  sim.iqSkew               = 0.0;
  sim.gainImbalanceBypass  = 1.0;
  sim.quadPhaseErrorBypass = 0.0;
  sim.iqSkewBypass         = 0.0;
  
  if(brick == 0)
    return err;

  if(using_sim)
    return sim;

  if(!RFNHCAL_loaded[brick-1])
    return err;

  rVal=RFNHCAL[brick-1]->Mod.GetModCalfactor(freq, statusCode);
  if(logCalData && RFNHCalLogFD){
    fprintf(RFNHCalLogFD," %7.4f %7.4f %.2e %7.4f %7.4f %.2e \n",
	    rVal.gainImbalance,rVal.quadPhaseError,rVal.iqSkew,rVal.gainImbalanceBypass,rVal.quadPhaseErrorBypass,rVal.iqSkewBypass);
  }
  return rVal;
}

/*********************************************************
 * SRC_IO::GetCalTemperature
 *********************************************************/
double SRC_IO::GetCalTemperature(unsigned slot){
  
  unsigned brick = SLOT_TO_BRICK(slot);
  double temp;
  
  if(using_sim)
    return 40.0;

  if(!RFNHCAL_loaded[brick-1])
  {
      UTL_ReportError (UTL_ERR_GENERIC_WARNING, "NIGHTHAWK cal table not loaded", UTL_VOID, NO_SITES, "Brick:", FloatS(brick), __FILE__, __LINE__);
      return NH_BAD_CAL_FACTOR_D;
  }
  
  temp = RFNHCAL[brick-1]->GetTemperature();
  if(logCalData && RFNHCalLogFD){
        fprintf(RFNHCalLogFD," temperature: %3.2f \n",temp);
  }
  
  return temp;
}

 /********************************************************
 * SRC_IO::DiagWrite/Read
 *******************************************************/
void SRC_IO::DiagWrite(unsigned slot, unsigned reg, unsigned value){
   if(reg>=MAX_SRC_REGISTERS)
     return;
   WriteSrcCpld(slot,(SRC_CPLD_REGISTER) reg,value);
}
unsigned SRC_IO::DiagRead(unsigned slot, unsigned reg){
   if(reg>=MAX_SRC_REGISTERS)
     return 0xffffffff;;
  return ReadSrcCpld(slot, (SRC_CPLD_REGISTER) reg,reg);
}
/********************************************************
 * SRC_IO::WriteSrcCpld
 *******************************************************/
void SRC_IO::EnableDelay(bool enable){
  enableDelay=enable;
}
void SRC_IO::WriteSrcCpld(unsigned slot,SRC_CPLD_REGISTER  reg, unsigned Dout){
  if (isLogOn())
    logStatus("SRC_IO:WriteSrcCpld  reg=0x%04x data=0x%04x",reg,Dout);

  regCache[reg]=Dout;
  WriteFPGARegister(slot,FPGA_SRC_DIN,(unsigned)((reg<<16)+(Dout & 0xffff)),enableDelay);
}
/********************************************************
 * SRC_IO::ReadSrcCpld
 *******************************************************/
unsigned SRC_IO::ReadSrcCpld(unsigned slot, SRC_CPLD_REGISTER reg,unsigned simData){
  unsigned value;

    WriteFPGARegister(slot,FPGA_SRC_DIN,(unsigned)((reg|0x20)<<16),enableDelay);
    value=ReadFPGARegister(slot,FPGA_SRC_DOUT,regCache[reg]);
  if (isLogOn())
    logStatus("        IO:ReadSrcCpld  reg=0x%04x data=0x%04x",reg,value);
  return value;
}

/********************************************************
 * SRC_IO::InitializeVersion
 *******************************************************/
void SRC_IO::InitializeVersion(unsigned slot){
  std::string pn, sn, rev;
  char buf[1000];

    ReadNighthawkBoardInfo(slot, pn, sn, rev, SRC_MODULE_INFO);
    
    logStatus("SOURCE BOARD INFO: Slot=%d Part Number=%s Serial Number=%s Revision=%s",
	      slot, pn.c_str(), sn.c_str(),rev.c_str());
    
	// SPR 157800
	// Default the version to 2 since that is what is manufactured today,
	// and is primarily what is in the field.
	// The alternative is to default to -1 indicating invalid board info which will cause the SRC module initialization to terminate,
	// leaving the module partially initialized, or 0  which will inititalize a few modules correctly,
	// but most incorrectly. There is no version 01 of the SRC module.

      if(slot == GetNHBrickSlot(1))
	    SrcModuleVersion_Brick1=2;
      else if(slot == GetNHBrickSlot(2))
	    SrcModuleVersion_Brick2=2;

	if(pn.compare("974-1445-00")==0)
	{
	  if(slot == GetNHBrickSlot(1))
		SrcModuleVersion_Brick1=0;
	  else if(slot == GetNHBrickSlot(2))
		SrcModuleVersion_Brick2=0;
	}

	if(NULL == RFNHCalLogFD)
    RFNHCalLogFD=fopen("/tmp/RFNHSrcCal.Log", "w"); 

	if(RFNHCalLogFD)
	{
	  fprintf(RFNHCalLogFD,"IN: SRC_IO::InitializeVersion \n");
      fprintf(RFNHCalLogFD,"    SRC module Ver: Brick1=%d Brick2=%d\n",SrcModuleVersion_Brick1,SrcModuleVersion_Brick2);
	  fprintf(RFNHCalLogFD,"    SRC BOARD INFO: Slot=%d Part Number=%s Serial Number=%s Revision=%s\n",
	      slot, pn.c_str(), sn.c_str(),rev.c_str());
    }

}

/********************************************************
 * SRC_IO::Initialize
 *******************************************************/
void SRC_IO::Initialize(unsigned slot, bool pwrUp){

  logStatus("IN: SRC_IO::Initialize");
  if(pwrUp){
    WriteFPGARegister(slot,FPGA_SRC_CLK_WAIT_REG,(unsigned)RFNH_FPGA_CLK_WAIT_VALUE);
    WriteSrcCpld(slot, ENABLE, 0xffc);//Turn on all amps
    WriteSrcCpld(slot, SRC_PATH,0x3000);//Turn on VMODE_PA2 and leave on per Craig

	InitializeVersion(slot);
  }

  SetSrcPath(slot, SRC_ISOL);
  SetSrcFilterMux(slot, 0);//Set to isolation

  SetSrcDsa1(slot,31.75);
  if(NULL != RFNHSrcDsa1)  RFNHSrcDsa1->SetCache(0,31.75);

  SetSrcDsa2(slot,31.75);
  if(NULL != RFNHSrcDsa2)  RFNHSrcDsa2->SetCache(0,31.75);

}

/********************************************************
 * SRC_IO::GetAdc
 * 
 * There is an issue with the ADC chip that it's reference voltage
 * needs to settle before we can start an acquisition. The data sheet calls for 
 * typical time of 5ms however it's been measured to take as much as 40ms/. 
 * So we decided on an overkill of 200ms.
 * 
 * On subsequent calls, we've determined that it takes about 20us - 30us
 * before the analog front end becomes stable so we've added 100us
 * delay on all subsequent reads.
 * 
 * After an acquisition has been started(writing to the ADC_START
 * register), it should take about 5us before data is retrieved from the
 * chip so we've added a 10us delay after the write.
 *
 * The inner loop is probably not necessary since the 10us delay should cover
 * the time to retrieve the data but is overkill in case it takes longer
 *******************************************************/
unsigned SRC_IO::GetAdc(unsigned slot,RFNHSrcAdcS sel, unsigned averages){

  static bool firstPassBrick1=true;
  static bool firstPassBrick2=true;
  unsigned simValue=0xC000+(sel.GetScalarValue()*2000);

  logStatus("IN: SRC_IO::GetAdc");
  unsigned value=0, readback=0;
  unsigned thisBrick=0;
  if(slot == GetNHBrickSlot(1))
     thisBrick=1;
  else if(slot == GetNHBrickSlot(2))
    thisBrick=2;

  WriteSrcCpld(slot, ADC_SELECT, sel); //Select ADC Mux input


  if( ( (thisBrick == 1) && firstPassBrick1) ||  ((thisBrick==2) &&firstPassBrick2))
    msecWait(200); //1st time through wait for reference voltage to stablize
  else
    usecWait(100); //Rest of times wait for MUX input to stabalize


  for(unsigned j=0; j<averages; j++)
    {
      WriteSrcCpld(slot, ADC_START,0);  //Start Conversion
      usecWait(10);  //Wait for FPGA to read back result over serial line
      for(int i=0; i<100; i++)//Should never exceed this loop
	{
	  readback=ReadSrcCpld(slot, ADC_READ, simValue);
	  if((readback&0xC000) == 0xc000){
	    break ;
	  }
	}
      value+=readback & 0x3fff;
    }
  if(thisBrick == 1) 
    firstPassBrick1=false;
  if(thisBrick == 2) 
    firstPassBrick2=false;
  
  return value/averages;
    
}

/********************************************************
 * SRC_IO::SetSrcPath
 *******************************************************/
void SRC_IO::SetSrcPath(unsigned slot, RFNHSourcePathS path){

  int ver=-1;
  if(slot == GetNHBrickSlot(1))
    ver=SrcModuleVersion_Brick1;
  else if(slot == GetNHBrickSlot(2))
    ver=SrcModuleVersion_Brick2;

  logStatus("IN: SRC_IO::SetSrcPath path=%d version=%d",path.GetScalarValue(),ver);
  if( (path==SRC_PATH_UNKNOWN) || (ver == -1) )
    return;

  if(ver == 0)
    WriteSrcCpld(slot,SRC_PATH,pathBits[path.GetScalarValue()]);
  else
    WriteSrcCpld(slot,SRC_PATH,V2pathBits[path.GetScalarValue()]);
}
/********************************************************
 * SRC_IO::GetSrcPath
 *******************************************************/
StringS SRC_IO::GetSrcPath(unsigned slot, unsigned gainStage){

  StringS text = "UNKNOWN";
  int ver=-1;
  RFNHSourcePathS path = SRC_PATH_UNKNOWN;
  if(gainStage<1 || gainStage>2)
    return text;
  if(slot == GetNHBrickSlot(1))
    ver=SrcModuleVersion_Brick1;
  else if(slot == GetNHBrickSlot(2))
    ver=SrcModuleVersion_Brick2;


  unsigned reg = ReadSrcCpld(slot,SRC_PATH,0) | SRC_PATH_EN;
  if(ver>=2){
    switch(reg)
      {
      case V2_THRU_THRU:
	text = "THRU";
	break;
      case V2_GAIN_THRU:
	if(gainStage==1)
	  text = "20 dB";
	else
	  text="THRU";
	break;
      case V2_THRU_GAIN_LF:
	if(gainStage==1)
	  text="THRU";
	else
	  text="20 dB";
	break;
      case V2_THRU_GAIN_HF:
	if(gainStage==1)
	  text="THRU";
	else
	  text="29 dB";
	break;
      case V2_GAIN_GAIN_LF:
	if(gainStage==1)
	  text = "20 dB";
	else
	  text="20 dB";
	break;
      case V2_GAIN_GAIN_HF:
	if(gainStage==1)
	  text = "20 dB";
	else
	  text="29 dB";
	break;
      case V2_ISOL:
	text = "SRC_ISOL";
	break;
      default:
	text = "UNKNOWN";
	break;
	}; //end switch
  }
  return text;
}

/******************************************************
 * SRC_IO::SetSrcFilterMux
 ***********************************************************/
void SRC_IO::SetSrcFilterMux(unsigned slot, double freq){

  logStatus("IN: SRC_IO::SetSrcFilterMux");

  if(freq ==0)
    WriteSrcCpld(slot,SRC_FILTER,SRC_FREQ_ISOL);
  else if(freq <= 110e6)
    WriteSrcCpld(slot,SRC_FILTER,SRC_FREQ_LT_108MHZ);
  else if(freq <=440e6)
    WriteSrcCpld(slot,SRC_FILTER,SRC_FREQ_108_440MHZ);
  else if(freq <=930e6)
    WriteSrcCpld(slot,SRC_FILTER,SRC_FREQ_440_920MHZ);
  else if(freq <=2600e6)
    WriteSrcCpld(slot,SRC_FILTER,SRC_FREQ_920_2500MHZ);
  else
    WriteSrcCpld(slot,SRC_FILTER,SRC_FREQ_GT_2500MHZ);
}

/******************************************************
 * SRC_IO::SetSrcFilterMux
 ***********************************************************/
void SRC_IO::SetSrcFilterMux(unsigned slot, NH_SOURCE_FILTER_MUX filter_point){

  logStatus("IN: SRC_IO::SetSrcFilterMux from filter point");
  WriteSrcCpld(slot,SRC_FILTER,filter_point);
}


/******************************************************
 * SRC_IO::GetSrcFilterMux
 ***********************************************************/
StringS SRC_IO::GetSrcFilterMux(unsigned slot){
  StringS text;

  NH_SOURCE_FILTER_MUX mux = (NH_SOURCE_FILTER_MUX)( (ReadSrcCpld(slot,SRC_FILTER,0) | SRC_MUX_EN) & ~(SRC_S2+SRC_S1));//Ignore BB_IQ filter bits

  switch(mux)
    {
    case SRC_FREQ_LT_108MHZ:
      text="SRC_FREQ_LT_108MHZ";
      break;
    case SRC_FREQ_108_440MHZ:
      text="SRC_FREQ_108_440MHZ";
      break;
    case SRC_FREQ_440_920MHZ:
      text="SRC_FREQ_440_920MHZ";
      break;
    case SRC_FREQ_920_2500MHZ:
      text="SRC_FREQ_920_2500MHZ";
      break;
    case SRC_FREQ_GT_2500MHZ:
      text="SRC_FREQ_GT_2500MHZ";
      break;
    case SRC_FREQ_ISOL:
      text="SRC_FREQ_ISOL";
      break;
    default:
      text="UNKNOWN";
      break;
    };
  return text;
}

/********************************************************
 * SRC_IO::SetSrcBBFilter
 *******************************************************/
void SRC_IO::SetSrcBBFilter(unsigned slot, RFNHSourceFilterS filter){
  unsigned Ufilter=filter.GetScalarValue();

  logStatus("IN: SRC_IO::SetSrcBBFilter filter=0x%04x",Ufilter);
  WriteSrcCpld(slot,SRC_FILTER,Ufilter);
}
/********************************************************
 * SRC_IO::GetSrcBB_I_Filter
 *******************************************************/
StringS SRC_IO::GetSrcBB_I_Filter(unsigned slot){
  StringS filter;

  unsigned reg = ReadSrcCpld(slot,SRC_FILTER,0);
  reg &=RF_I_FILTER_BIT;
  if(reg)
     filter="RF_I_FILTER_50MHZ_LP";
  else
    filter="RF_I_FILTER_BYPASS";

  return filter;
}
/********************************************************
 * SRC_IO::GetSrcBB_Q_Filter
 *******************************************************/
StringS SRC_IO::GetSrcBB_Q_Filter(unsigned slot){
  StringS filter;

  unsigned reg = ReadSrcCpld(slot,SRC_FILTER,0);
  reg &=RF_Q_FILTER_BIT;
  if(reg)
    filter="RF_Q_FILTER_50MHZ_LP";
  else
    filter="RF_Q_FILTER_BYPASS";

  return filter;
}
/********************************************************
 * 
 *******************************************************/
void SRC_IO::SetSrcDsa(unsigned slot, RFNHSrcDsaSelS sel, unsigned value){
  unsigned Usel=sel.GetScalarValue();

  logStatus("IN: SRC_IO::SetSrcDSA sel=0x%04x",Usel);
  WriteSrcCpld(slot, DSA_ENABLE,Usel);
  // BOB Tem remove after "Push Back" change to fpga ->  nanoWait(10000);
  // nanoWait(10000);
  WriteSrcCpld(slot, DSA_DATA, value&0x7f);
}
/********************************************************
 * 
 *******************************************************/
void SRC_IO::SetSrcDsa1(unsigned slot, double value){

    unsigned Uval;
    value = (value < 0) ? 0.0 : (value > 31.75) ? 31.75 : value;

    Uval=(unsigned)(round(value*4.0));
    SetSrcDsa(slot,SRC_1,Uval);
    if(NULL != RFNHSrcDsa1)
    {
        if(GetNHBrickSlot(1) ==slot)
            RFNHSrcDsa1->SetCache(0,value);
        else
            RFNHSrcDsa1->SetCache(4,value);
    }

}
/********************************************************
 * 
 *******************************************************/
void SRC_IO::SetSrcDsa2(unsigned slot, double value){
    //BOB need to get cal factor
    unsigned Uval;
    value = (value < 0) ? 0.0 : (value > 31.75) ? 31.75 : value;

    Uval=(unsigned)(round(value*4.0));
    SetSrcDsa(slot,SRC_2,Uval);
    if(NULL != RFNHSrcDsa2)
    {
        if(GetNHBrickSlot(1) ==slot)
            RFNHSrcDsa2->SetCache(0,value);
        else
            RFNHSrcDsa2->SetCache(4,value);
    }
}
/********************************************************
 * 
 *******************************************************/
void SRC_IO::SetSrcOutputDsa(unsigned slot, unsigned chan, double value){
  RECV_IO::SetRecvDsa(slot, SRC_DSA,chan, value);
}
/********************************************************
 * 
 *******************************************************/
void SRC_IO::DumpSrcState(unsigned slot){

unsigned reg=ReadSrcCpld(slot, SRC_FILTER, 0);

  printf("SOURCE PATH: \n");
  printf("          BB_IF_FILTER   BB_Q_FILTER    PA2   Stage 1      Stage 2     DSA1       DSA2         DSA3\n");
  printf("          -----------    -----------    ---   -------      -------     -------    -------      -------\n");
  if(reg & 0x1)
  printf("          50Mhz LowPass  ");
 else
  printf("          Bypass         ");

 if(reg & 0x100)
  printf("50Mhz LowPass  ");
 else
  printf("Bypass         ");

 reg=ReadSrcCpld(slot, SRC_PATH, 0);
 if(reg & 0x1000)
  printf("ON    ");
 else
  printf("OFF   ");

 if((reg & 0x5)==0x5)
  printf("THRU         ");
 else if((reg & 0x5)==0x0)
  printf("GAIN(LNA1)   ");
 else if((reg & 0x5)==0x1)
  printf("ISOL         ");
 else
  printf("UNKNOWN      ");

 if((reg & 0x0550)==0x500)
  printf("THRU        ");
 else if((reg & 0x0550)==0x00)
  printf("GAIN(LNA2)  ");
 else if((reg & 0x0550)==0x0550)
  printf("GAIN(PA2)   ");
 else if((reg & 0x0550)==0x0400)
  printf("ISOL       ");
 else
  printf("UNKNOWN    ");

   printf("%5.2f db  ",RFNHSrcDsa1->GetCache(0));
   printf("%5.2f db\n",RFNHSrcDsa2->GetCache(0));


}

/********************************************************
 * SRC_IO::GetTemp
 *******************************************************/
double SRC_IO::GetTemperature(unsigned slot)
{
	double srcTemp =0;
	double adcVolts = 0;
	
    if(using_sim)
        return 40.0;
        
	adcVolts = GetAdcVoltage(slot, LG_DET_TEMP, 10);
	
	//convert volts to degrees C
	srcTemp = adcVolts*500.0 - 275; //copied conversion from jkondel SRC.cpp file which results in 25.0 degrees at 600mV with a 2mV/degree slope
	
	return srcTemp;
}

/********************************************************
 * SRC_IO::GetAdcVoltage
 *******************************************************/
double SRC_IO::GetAdcVoltage(unsigned slot,RFNHSrcAdcS sel, unsigned average){

  double readback=0.0;
  double accumulate = 0.0;

  logStatus("IN: SRC_IO::GetAdcVoltage");

  for(unsigned j=0; j<average; j++)
  {
    readback = (double)GetAdc(slot,LG_DET_TEMP,1);
    accumulate += readback*(4.096/16384);
  }
  
  return (accumulate/(double)average);
}

/********************************************************
 * SRC_IO::isTempInRange
 *******************************************************/
bool SRC_IO::isTemperatureInRange(unsigned slot, double range){   

    bool result = 0;
    double curTemp;
    double calTemp;

    //Read temperature from cal file
    calTemp = GetCalTemperature(slot);
    
    // If the returned calibration temperature is the default value
    // then we can't make a meaningful comparison.
    if (NH_DEFAULT_CAL_TEMP == calTemp)
        return 1;   
        
    //Get current temperature
    curTemp = GetTemperature(slot);
   
    //Temperature within range?
    if((curTemp <= calTemp + range) && (curTemp >= calTemp - range))
        result = 1; 

    return result;
}
