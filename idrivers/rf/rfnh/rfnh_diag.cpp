// ------------------------------------------------
//  Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// NightHawk RF Physical driver
// 2011-12-21 rnardi
// ------------------------------------------------


// unison
#include "rfnh.h"
#include "rfnh_driver.h"
#include "rfnh_properties.h"
#include "include/dev/UTLRFDiagSupport.h"
#include "nh_dig_io.h"
#include "nh_synth_io.h"
#include "nh_awg_io.h"
#include "nh_cpe_io.h"

#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "calfixture/RF32CalFixture.h"

using namespace std;

extern RFNH_HARDWARE * RFNHHW;
extern StringS headType;
	
// ------------------------------------------------
//  UTL_RFNH_PR_REGISTER
//
//  diagnostic driver only
// ------------------------------------------------
class UTL_RFNH_PR_REGISTER : public UTL_PROPERTY_STRUCT
{
public:
  
  // constructor
  UTL_RFNH_PR_REGISTER(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
  {
  }
	
  // write
  void Write (const UTL_GENERIC_STRUCT& value) 
  {
    

    const UTL_RF_REGISTER_STRUCT& st = (const UTL_RF_REGISTER_STRUCT&)value;
    unsigned addr=st.Address;
    unsigned data=st.Value;
    unsigned brick=st.Brick.GetScalarValue();
    unsigned slot;
    if(brick <1 || brick>2)
      slot=-1;
    else
      slot=GetNHBrickSlot(brick);
    if(slot==-1){
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Brick Not valid", UTL_VOID, NO_SITES, "Property", this->GetName(), "Brick", IntS(brick), "Task", IntS(st.Task), __FILE__, __LINE__);
      return;
    }

    switch (st.Task){
      // brick write
      case UTL_RF_REGISTER_BRICK_WRITE_TASK:
	WriteFPGARegister(slot, addr, data);
	break;
      
	// brick read
      case UTL_RF_REGISTER_BRICK_READ_TASK:
	  st.Value=0;
	  st.Value=ReadFPGARegister(slot, addr, 0xFEED);
	break;
	
      default:
	break;
    }
  }
};


// ------------------------------------------------
//  UTL_RFNH_PR_NIGHTHAWK_IO
//
//  diagnostic driver only
// -----------------------------------------------
class UTL_RFNH_PR_NIGHTHAWK_IO : public UTL_PROPERTY_STRUCT
{
public:
  
  // constructor
  UTL_RFNH_PR_NIGHTHAWK_IO(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
  {
  }
  void Write (const UTL_GENERIC_STRUCT& value) 
  {
    const UTL_RF_NH_IO_STRUCT& st = (const UTL_RF_NH_IO_STRUCT&)value;

    logStatus("IN: UTL_RFNH_PR_NIGHTHAWK_IO::Write task=%d",st.Task);
    unsigned UBrick=st.Brick;
    unsigned slot;
    unsigned temp;
    AWG_IO::DAC_SELECT sel;

    if(st.Task==UTL_RF_NH_SET_DMDX_HEAD_TYPE_TASK){
		headType = "DMDx";
		return;
    }
	if(st.Task==UTL_RF_NH_AUTOCAL_LB_CONNECT_CLOCK_TO_PORT){
		//Port Number here are the RFNH port number (1-8)
		unsigned port = st.Reg;
		logStatus("RFNH Diag Received UTL_RF_NH_AUTOCAL_LB_CONNECT_CLOCK_TO_PORT command. Port %d\n", port);

		if (!CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
		{
			UTL_ReportError
			(
				UTL_ERR_INVALID_PARAMETER,
				"Autocal Connect:  Cal fixture is not open",
				NO_SITES,
				UTL_VOID,
				__FILE__,
				__LINE__
			);
			return;
		}

		CalFixtureClass::GetCalFixture()->StartConnections();
		CalFixtureClass::GetCalFixture()->Connect(RF_AUTOCAL_THRU, port <= 4? 2:4 , port); //Nighthawk clock is on RF32 port 2 for Brick 1 and RF32 Port 4 for Brick 2
		CalFixtureClass::GetCalFixture()->EndConnections();
		return;
	}
	if(st.Task==UTL_RF_NH_AUTOCAL_LB_CONNECT_PORT_TO_PORT){
		//Port Numbers here are the RF32 loadboard port number (1-32)
		unsigned port1 = st.Reg;
		unsigned port2 = st.Value;
		logStatus("RFNH Diag Received UTL_RF_NH_AUTOCAL_LB_CONNECT_PORT_TO_PORT command. Port %d to Port %d\n", port1, port2);

		if (!CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
		{
			UTL_ReportError
			(
				UTL_ERR_INVALID_PARAMETER,
				"Autocal Connect:  Cal fixture is not open",
				NO_SITES,
				UTL_VOID,
				__FILE__,
				__LINE__
			);
			return;
		}

		CalFixtureClass::GetCalFixture()->StartConnections();
		CalFixtureClass::GetCalFixture()->Connect(RF_AUTOCAL_THRU, port1, port2);
		CalFixtureClass::GetCalFixture()->EndConnections();
		return;
	}
	if(st.Task==UTL_RF_NH_AUTOCAL_LB_CONNECT_PORT_TO_RESOURCE){
		//Port Numbers here are the RF32 loadboard port number (1-32)
		unsigned port = st.Reg;
		unsigned resource = st.Value;

		logStatus("RFNH Diag Received UTL_RF_NH_AUTOCAL_LB_CONNECT_PORT_TO_RESOURCE command. Port %d to Resource %d: %s\n", port, resource, resource == 0?"Ext Source": resource == 1?"Power Sensor":"Invalid Resource Number");
		if (resource > 1)
		{
			UTL_ReportError
			(
				UTL_ERR_INVALID_PARAMETER,
				"Autocal Connect Port to Resoure:  Invalid resource number",
				NO_SITES,
				UTL_VOID,
				__FILE__,
				__LINE__
			);
			return;
		}

		if (!CalFixtureClass::GetCalFixture()->CalFixtureIsOpen())
		{
			UTL_ReportError
			(
				UTL_ERR_INVALID_PARAMETER,
				"Autocal Connect:  Cal fixture is not open",
				NO_SITES,
				UTL_VOID,
				__FILE__,
				__LINE__
			);
			return;
		}

		CalFixtureClass::GetCalFixture()->StartConnections();
		if (0==resource)
		{
			//Connect port to external source
			CalFixtureClass::GetCalFixture()->Connect(RF_AUTOCAL_EXTERNAL_SOURCE, port, 0);
		}
		else
		{
			//Connect port to power sensor
			CalFixtureClass::GetCalFixture()->Connect(RF_AUTOCAL_POWER_SENSOR, port, 0);
		}
		CalFixtureClass::GetCalFixture()->EndConnections();
		return;
	}
    if(st.Task==UTL_RF_NH_ENABLE_LOG_TASK){
      turnLogOn();
      return;
    }
    if(st.Task==UTL_RF_NH_DISABLE_LOG_TASK){
      turnLogOff();
      return;
    }

    if(st.Brick != RF_BRICK_NONE)
      slot=GetNHBrickSlot(UBrick);
    else{
      slot=(st.chan>0 && st.chan<9)?(st.chan<5)?GetNHBrickSlot(1):GetNHBrickSlot(2):-1;
      logStatus("     Brick=RF_BRICK_NONE chan=%d slot=%d ",st.chan,slot);
    }
    if(slot == -1){
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Brick Not valid", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return;
    }
    unsigned chan=st.chan > 4 ? st.chan-4 : st.chan;
    switch (st.Task)
      {
      case UTL_RF_NH_WR_SRC_TASK:
	SRC_IO::DiagWrite(slot,st.Reg,st.Value);
	break;
      case UTL_RF_NH_WR_MEAS_TASK:
	RECV_IO::DiagWrite(slot,st.Reg,st.Value);
	break;
      case UTL_RF_NH_WR_SYNTH_TASK:
	SYN_IO::DiagWrite(slot,st.Reg,st.Value);
	break;
      case UTL_RF_NH_WR_DIG_TASK:
	DIG_IO::DiagWrite(slot,st.Reg,st.Value);
	break;
      case UTL_RF_NH_WR_CPE_TASK:
	CPE_IO::DiagWriteCPLDReg(slot,st.Reg,st.Value);
	break;
      case UTL_RF_NH_WR_AWG_TASK:
	switch(st.DAC)
	  {      
	  case I_DAC:
	  case Q_DAC:
	    sel=AWG_IO::IQ_DAC0;
	    break;
	  case I_CORR_DAC:
	  case Q_CORR_DAC:
	    sel=AWG_IO::CORR_DAC1;
	    break;
	  }
	AWG_IO::DiagWrite(slot,sel,st.page,st.Reg,st.Value);
	break;

      case UTL_RF_NH_RD_SRC_TASK:
	temp=SRC_IO::DiagRead(slot,st.Reg);
	st.rdData=temp;
	break;
      case UTL_RF_NH_RD_MEAS_TASK:
	temp=RECV_IO::DiagRead(slot,st.Reg);
	st.rdData=temp;
	break;
      case UTL_RF_NH_RD_SYNTH_TASK:
	temp=SYN_IO::DiagRead(slot,st.Reg);
	st.rdData=temp;
	break;
      case UTL_RF_NH_RD_DIG_TASK:
	temp=DIG_IO::DiagRead(slot,st.Reg);
	st.rdData=temp;
	break;
      case UTL_RF_NH_RD_CPE_TASK:
	temp=CPE_IO::DiagReadCPLDReg(slot,st.Reg);
	st.rdData=temp;
	break;
      case UTL_RF_NH_RD_AWG_TASK:
	switch(st.DAC)
	  {      
	  case I_DAC:
	  case Q_DAC:
	    sel=AWG_IO::IQ_DAC0;
	    break;
	  case I_CORR_DAC:
	  case Q_CORR_DAC:
	    sel=AWG_IO::CORR_DAC1;
	    break;
	  }
	temp=AWG_IO::DiagRead(slot,sel,st.page, st.Reg);
	st.rdData=temp;
	break;

      case UTL_RF_NH_RD_AWG_MEM_TASK:
	if(NH_STS_ERROR == AWG_IO::ReadMemory(slot,st.nElem,st.UmemData,st.startAddr))
	  UTL_ReportCriticalError("AWGNH ReadMemory");
	break;
      case UTL_RF_NH_WR_AWG_MEM_TASK:
	if(NH_STS_ERROR == AWG_IO::WriteMemory(slot,st.nElem,st.UmemData,st.startAddr))
	  UTL_ReportCriticalError("AWGNH WriteMemory");
	break;
      case UTL_RF_NH_START_AWG_TASK:
	AWG_IO::StartWaveform(slot,st.startAddr,st.nElem,st.loopCnt==0?1:st.loopCnt);

	break;
      case UTL_RF_NH_STOP_AWG_TASK:
	AWG_IO::StopWaveform(slot);
	break;
      case UTL_RF_NH_RD_DIG_MEM_TASK:
	if(NH_STS_ERROR ==DIG_IO::ReadMemory(slot,st.nElem,st.UmemData,st.startAddr))
	  UTL_ReportCriticalError("DIGNH ReadMemory");
	break;
      case UTL_RF_NH_WR_DIG_MEM_TASK:
	if(NH_STS_ERROR == DIG_IO::WriteMemory(slot,st.nElem,st.UmemData,st.startAddr))
	  UTL_ReportCriticalError("DIGNH WriteMemory");
	break;
      case UTL_RF_NH_RD_DIG_WAVEFORM_TASK:
	{
	  bool downConversion=false;
	  bool baseband=false;
	  double bbGainCalfactor=1.0;
	  double invalidMeasValue = 123.456;
	  bool lowPrecision=false;
	if(NH_STS_ERROR == DIG_IO::ReadWaveform(slot,st.startAddr,st.nElem,chan,st.DmemData,st.loopCnt2,downConversion ,
						baseband ,bbGainCalfactor , invalidMeasValue,lowPrecision,st.boolValue)) 
	  UTL_ReportCriticalError("DIGNH ReadWaveform");
	}
	break;
      case UTL_RF_NH_RD_DIG_WAVEFORM_LOW_PREC_TASK:
	{
	  bool downConversion=false;
	  bool baseband=false;
	  double bbGainCalfactor=1.0;
	  double invalidMeasValue = 123.456;
	  bool lowPrecision=true;
	if(NH_STS_ERROR == DIG_IO::ReadWaveform(slot,st.startAddr,st.nElem,chan,st.DmemData,st.loopCnt2,downConversion ,
						baseband ,bbGainCalfactor , invalidMeasValue,lowPrecision,st.boolValue)) 
	  UTL_ReportCriticalError("DIGNH ReadWaveform");
	}
	break;
      case UTL_RF_NH_START_DIG_TASK:
	DIG_IO::StartWaveform(slot,st.startAddr,st.nElem, st.loopCnt==0?1:st.loopCnt,false);//No DDC
	break;
      case UTL_RF_NH_START_DIG_DECIMATION_DOWNCONV_TASK:
	DIG_IO::StartWaveform(slot,st.startAddr,st.nElem, st.loopCnt==0?1:st.loopCnt, st.DeciRatio,st.SampleRate, st.NCOFreq);
	break;
      case UTL_RF_NH_STOP_DIG_TASK:
	DIG_IO::StopWaveform(slot);
	break;
      case UTL_RF_NH_START_SYNCHRONIZED_TASK:
	unsigned cntl;
	WriteFPGARegister(slot,FPGA_DMA_CTRL,1);//Reset FPGA DMA Engines

	WriteFPGARegister(slot,AWG_WAVEFORM_SADDR,st.startAddr & 0x0fffffff);
	WriteFPGARegister(slot,AWG_WAVEFORM_LEN,st.nElem & 0x0fffffff);
	WriteFPGARegister(slot,AWG_WAVEFORM_LOOP_CNT,st.loopCnt);

	WriteFPGARegister(slot,DIG_WAVEFORM_SADDR,st.startAddr2 & 0x0fffffff);
	WriteFPGARegister(slot,DIG_WAVEFORM_LEN,st.nElem2 & 0x0fffffff);
	WriteFPGARegister(slot,DIG_WAVEFORM_AVERAGES,st.loopCnt2);

	if(st.loopCnt==0 ||st.loopCnt==1)
	  cntl=0x20;//Set AWG generate single waveform
	else if(st.loopCnt>=0xffff)
	  cntl=0x40;//Set AWG Loop forever
	else
	  cntl=0x80;//Set AWG Loop n times
	cntl|=0x100;//Start DIG in ADC SAMPLE TRANSPARENT mode

	WriteFPGARegister(slot,FPGA_DMA_CTRL,cntl);//Start them

	break;
      case UTL_RF_NH_DUMP_MEAS_TASK:
	RECV_IO::DumpRecvSetup(slot);
	printf("\nLO FREQ:=%f\n\n",RFNHLOFrequency->GetCache(1));
	break;
      case UTL_RF_NH_DUMP_DIG_CONN_TASK:
	DIG_CONNECT::DumpConnections(slot);
	break;
      case UTL_RF_NH_CLEAR_WAVEFORM_BUFFER:
	DIG_IO::ClearWaveformBuffer(slot);
	break;

    case UTL_RF_NH_CPE_SET_POWER_STATE:
        CPE_IO::SetCpePowerState(slot, st.boolValue); 
        break;
   
    case UTL_RF_NH_CPE_FLASH_RD_CMD_TASK:
        {
            std::string err;
   //         printf("UTL_RF_NH_CPE_FLASH_RD_CMD_TASK: module 0x%x, cmd 0x%x, addr 0x%x \n", st.Reg, st.Value, st.startAddr);
            CPE_IO::CpeFlashReadRegister(slot, st.Reg, st.Value, st.startAddr, st.CmemData, st.nElem, err);
        }
        break;
   
    case UTL_RF_NH_CPE_FLASH_WR_CMD_TASK:
        {
            std::string err;
    //        printf("UTL_RF_NH_CPE_FLASH_WR_CMD_TASK: module 0x%x, cmd 0x%x, addr 0x%x \n", st.Reg, st.Value, st.startAddr);
            CPE_IO::CpeFlashWriteRegister(slot, st.Reg, st.Value, st.startAddr, st.CmemData, st.nElem, err);
        }
        break;
   
      default:
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	break;
      }
  }
};

// ------------------------------------------------
//  UTL_RFNH_PR_NIGHTHAWK_MODULE
//
//   diagnostic driver only
// ------------------------------------------------
class UTL_RFNH_PR_NIGHTHAWK_MODULE : public UTL_PROPERTY_STRUCT
{
public:
  
  // constructor
  UTL_RFNH_PR_NIGHTHAWK_MODULE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
  {
  }
  void Write (const UTL_GENERIC_STRUCT& value) 
  {
    // get reference to struct
    const UTL_RF_NH_MODULE_STRUCT& st = (const UTL_RF_NH_MODULE_STRUCT&)value;

    logStatus("IN: UTL_RFNH_PR_NIGHTHAWK_MODULE::Write task=%d",st.Task);

    unsigned path=st.SrcPath;//.GetScalarValue();
    RF_BRICK brick=st.Brick;
    unsigned UBrick=(unsigned) brick;
    unsigned extMuxSel=0;
     unsigned * dmaData = st.dmaAddr;
     unsigned numElements=st.dmaLen;

    unsigned *data_ptr = NULL, *data_ptr_end = NULL;
    unsigned slot;
    unsigned port;
    unsigned temp;

    AWG_IO::DAC_CHANNEL AwgDacChan;


    if(st.Task==UTL_RF_NH_QUERY_CPIN_TASK){
      st.BoolValue=true;
      return;
    }
     
    if(st.Brick != RF_BRICK_NONE)
      slot=GetNHBrickSlot(UBrick);
    else
      slot=(st.Port>0 && st.Port<9)?(st.Port<5)?GetNHBrickSlot(1):GetNHBrickSlot(2):-1;

    if(!using_sim && slot==-1){
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Brick Not valid", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return;
    }
    port=st.Port;
    if(port>4)
      port-=4;
   
    // check task
    switch (st.Task)
      {
	// ------------------------------------------------
	// ---------Read/Write Register Control
	// ------------------------------------------------
      case UTL_RF_NH_WRITE_REG_TASK:
	WriteFPGARegister(slot,st.UnsignedValue.GetScalarValue(),st.UnsignedValue2.GetScalarValue());
	break;
	
      case UTL_RF_NH_READ_REG_TASK:
	temp=ReadFPGARegister(slot,(unsigned)(st.UnsignedValue.GetScalarValue()),(unsigned)0xB0B);
	st.UnsignedRetValue=temp;
	break;
	// ------------------------------------------------
	// ------------SRC Control tasks
	// ------------------------------------------------
      case UTL_RF_NH_SOURCE_BB_FILTER_TASK:
	SRC_IO::SetSrcBBFilter(slot,st.SrcFilter);
	break;
	
      case UTL_RF_NH_SOURCE_LO_FILTER_TASK:
	SRC_IO::SetSrcFilterMux(slot,st.doubleValue);
	break;
	
      case UTL_RF_NH_SOURCE_PATH_TASK:
	SRC_IO::SetSrcPath(slot, st.SrcPath);
	break;
      case UTL_RF_NH_SOURCE_DSA_TASK:
	SRC_IO::SetSrcDsa(slot, st.SrcDsa,st.UnsignedValue.GetScalarValue());
	break;
	// ------------------------------------------------
	// ------------DIG Control-------------------------
	// ------------------------------------------------
      case UTL_RF_NH_DIG_PATH_TASK:
#ifdef BOB
	switch(st.DigPath)
	  {
	  case CONN_BB_CAL:
	    DIG_CONNECT::ConnectBBCalDac(slot, port);
	    break;
	  case CONN_IF: 
	    DIG_CONNECT::ConnectIF(slot, port);
	    break;
	  case CONN_BB_GAIN_1_55_HIZ: 
	    DIG_CONNECT::ConnectBBDiag(slot, port, DIG_CONNECT::BB_GAIN_1_55, DIG_CONNECT::BB_HIZ);
	    break;
	  case CONN_BB_GAIN_1_55_LOZ: 
	    DIG_CONNECT::ConnectBBDiag(slot, port, DIG_CONNECT::BB_GAIN_1_55,DIG_CONNECT::BB_50_OHMS);
	    break;
	  case CONN_BB_GAIN_4_HIZ:
	    DIG_CONNECT::ConnectBBDiag(slot, port, DIG_CONNECT::BB_GAIN_4, DIG_CONNECT::BB_HIZ);
	    break;
	  case CONN_BB_GAIN_4_LOZ:
	    DIG_CONNECT::ConnectBBDiag(slot, port, DIG_CONNECT::BB_GAIN_4,DIG_CONNECT::BB_50_OHMS);
	    break;
	  case CONN_BB_GAIN_16_HIZ:
	    DIG_CONNECT::ConnectBBDiag(slot, port,DIG_CONNECT::BB_GAIN_16 , DIG_CONNECT::BB_HIZ);
	    break;
	  case CONN_BB_GAIN_16_LOZ:
	    DIG_CONNECT::ConnectBBDiag(slot, port,DIG_CONNECT::BB_GAIN_16 ,DIG_CONNECT::BB_50_OHMS);
	    break;
	  case CONN_OFFSET_DUT:
	    DIG_CONNECT::ConnectOffset(slot, port,DIGNH_OFFSET_DUT);
	    break;
	  case CONN_OFFSET_INTERNAL_GND:
	    DIG_CONNECT::ConnectOffset(slot,port,DIGNH_OFFSET_GND);
	    break;
	  };
	break;
#endif
      case UTL_RF_NH_DIG_BB_TASK:
      case UTL_RF_NH_DIG_BB_CALIBRATION_TASK:

	DIG_CONNECT::BB_INPUT_GAIN gain;
	DIG_CONNECT::BB_INPUT_Z z;
	DIG_CONNECT::BB_DC_OFFSET off;
	logStatus("    gain=%d ",st.BBGain.GetScalarValue());
	logStatus("    z=%d ",st.BBz.GetScalarValue());
	logStatus("    off=%d",st.BBOffset.GetScalarValue());
	switch(st.BBGain)
	  {
	  case NH_BB_GAIN_1P55:
	    gain=DIG_CONNECT::BB_GAIN_1_55;
	    break;
	  case NH_BB_GAIN_4:
	    gain =DIG_CONNECT::BB_GAIN_4 ;
	    break;
	  case NH_BB_GAIN_16:
	    gain =DIG_CONNECT::BB_GAIN_16 ;
	    break;
	  };

	switch(st.BBz)
	  {
	  case NH_BB_HIZ:
	    z =DIG_CONNECT::BB_HIZ;
	    break;
	  case NH_BB_LOZ:
	    z =DIG_CONNECT::BB_50_OHMS ;
	    break;
	  };

	switch(st.BBOffset)
	  {
	  case NH_BB_GND:
	    off =DIG_CONNECT::BB_GND ;
	    break;
	  case NH_BB_DUT:
	    off =DIG_CONNECT::BB_USER_DC ;
	    break;
	  };
	if(st.Task == UTL_RF_NH_DIG_BB_TASK)
	  DIG_CONNECT::ConnectBBDiag(slot,port,gain,z,off);
	else
	  DIG_CONNECT::ConnectBBForCalibration(slot,port,gain,z,off);
	break;
      case UTL_RF_NH_DIG_IF_TASK:
	DIG_CONNECT::ConnectIF(slot,port);
	break;
      case UTL_RF_NH_DIG_CAL_IF_TASK:
	DIG_CONNECT::ConnectCalIF(slot,port);
	break;
      case UTL_RF_NH_DIG_CAL_BB_OFF_TASK:
	{
	  DIG_CONNECT::BB_INPUT_GAIN gain;
	  switch(st.BBGain)
	    {
	    case NH_BB_GAIN_1P55:
	      gain=DIG_CONNECT::BB_GAIN_1_55;
	      break;
	    case NH_BB_GAIN_4:
	      gain =DIG_CONNECT::BB_GAIN_4 ;
	      break;
	    case NH_BB_GAIN_16:
	      gain =DIG_CONNECT::BB_GAIN_16 ;
	      break;
	    };
	  DIG_CONNECT::BB_INPUT_Z z;
	  if(st.BBz == NH_BB_HIZ)
	    z=DIG_CONNECT::BB_HIZ;
	  else
	    z=DIG_CONNECT::BB_50_OHMS;

	  DIG_CONNECT::BB_DC_OFFSET off = DIG_CONNECT::BB_GND;
	  if(st.BBOffset != UTL_VOID)
	    if(st.BBOffset == NH_BB_DUT)
	      off = DIG_CONNECT::BB_USER_DC;
	  DIG_CONNECT::ConnectCalBBOffset(slot, port, gain,z, off);
	}
	break;
      case UTL_RF_NH_DIG_CAL_BB_GAIN_Z_TASK:
	{
	  DIG_CONNECT::BB_INPUT_GAIN gain;
	  switch(st.BBGain)
	    {
	    case NH_BB_GAIN_1P55:
	      gain=DIG_CONNECT::BB_GAIN_1_55;
	      break;
	    case NH_BB_GAIN_4:
	      gain =DIG_CONNECT::BB_GAIN_4 ;
	      break;
	    case NH_BB_GAIN_16:
	      gain =DIG_CONNECT::BB_GAIN_16 ;
	      break;
	    };
	  DIG_CONNECT::BB_INPUT_Z z;
	  if(st.BBz == NH_BB_HIZ)
	    z=DIG_CONNECT::BB_HIZ;
	  else
	    z=DIG_CONNECT::BB_50_OHMS;
	  DIG_CONNECT::BB_DC_OFFSET off = DIG_CONNECT::BB_GND;


	  if(st.BBOffset != UTL_VOID)
	    if(st.BBOffset == NH_BB_DUT)
	      off = DIG_CONNECT::BB_USER_DC;
	  DIG_CONNECT::ConnectCalBBGainZ(slot, port, gain,z, off);
	}
	break;
      case UTL_RF_NH_DIG_CAL_BB_GAIN_TASK:
	{
	  DIG_CONNECT::BB_INPUT_GAIN gain;
	  switch(st.BBGain)
	    {
	    case NH_BB_GAIN_1P55:
	      gain=DIG_CONNECT::BB_GAIN_1_55;
	      break;
	    case NH_BB_GAIN_4:
	      gain =DIG_CONNECT::BB_GAIN_4 ;
	      break;
	    case NH_BB_GAIN_16:
	      gain =DIG_CONNECT::BB_GAIN_16 ;
	      break;
	    };
	  DIG_CONNECT::ConnectCalBBGain(slot, port, gain);
	}
	break;
      case UTL_RF_NH_DIG_DEVICE_TASK:
	if(st.DigDevice==DIG_2704_DAC)
	  DIG_DAC::WriteDacValue(slot, st.DigDeviceData, st.DigDeviceChan);
	else if(st.DigDevice==DIG_9912_DDS)
           DIG_IO::WriteDevice(slot,DIG_IO::DDS_9912, st.DigDeviceChan, st.DigDeviceChan, st.DigDeviceData);
	//	else if(st.DigDevice == DIG_9255_ADC)
	//DIG_IO::DiagWriteADCReg(slot, st.DigDeviceChan, st.DigDeviceCmdAddr, st.DigDeviceData);
	break;

      case UTL_RF_NH_DIG_SET_ADC_TASK:
	DIG_ADC::DiagWriteADCReg(slot, st.DigDeviceChan, st.DigDeviceCmdAddr, st.DigDeviceData);
	break;

      case UTL_RF_NH_DIG_SAMPLE_RATE_TASK:
	if(st.doubleValue<25e6 || st.doubleValue>125e6)
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DIG sample rate  <25Mhz or >125Mhz", UTL_VOID, NO_SITES, 
			  "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	DIG_IO::SetSampleRate(slot,st.doubleValue);
	break;

      case UTL_RF_NH_DIG_WAIT_TASK:
	st.BoolValue=DIG_IO::WaitDiag(slot,st.doubleValue);
	break;

      case UTL_RF_NH_DIG_WAIT_CHAN_TASK:
	st.BoolValue=DIG_IO::Wait(slot,st.doubleValue,port);
	break;

	/***************************************************
	 ****************AWG Control
	 ***************************************************/
      case UTL_RF_NH_AWG_PATH_TASK:
	switch(st.AwgPath.GetScalarValue())
	  {
	  case OUTPUT_TO_BB:
	    AWG_IO::SetPath(slot,AWG_IO::BB_OUTPUT);
	    break;
	  case OUTPUT_TO_SRC_MOD:
	    AWG_IO::SetPath(slot,AWG_IO::SRC_MOD_OUTPUT);
	    break;
	  case OUTPUT_TO_CAL:
	    AWG_IO::SetPath(slot,AWG_IO::CAL_OUTPUT);
	    break;
	  }
	break;

      case UTL_RF_NH_AWG_DC_OUTPUT_TASK:
	if(st.doubleValue>1 ||st.doubleValue <-1)
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DC OUTPUT exceeds 300mv", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	switch(st.AwgDac)
	  {
	  case I_DAC:
	    AwgDacChan=AWG_IO::DAC_I;
	    break;
	  case Q_DAC:
	    AwgDacChan=AWG_IO::DAC_Q;
	    break;
	  case I_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_I_CORR;
	    break;
	  case Q_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_Q_CORR;
	    break;
	  }
	AWG_IO::DiagSetDC(slot,AwgDacChan,st.doubleValue);
	break;

      case UTL_RF_NH_AWG_OFFSET_TASK:
	if(st.doubleValue>1 ||st.doubleValue <-1)
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DC OFFSET exceeds 1v", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	switch(st.AwgDac)
	  {
	  case I_DAC:
	    AwgDacChan=AWG_IO::DAC_I;
	    break;
	  case Q_DAC:
	    AwgDacChan=AWG_IO::DAC_Q;
	    break;
	  case I_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_I_CORR;
	    break;
	  case Q_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_Q_CORR;
	    break;
	  }
	AWG_IO::DiagSetOffset(slot,AwgDacChan, st.doubleValue);
	break;

      case UTL_RF_NH_AWG_GAIN_TASK:
	if(st.doubleValue>1 ||st.doubleValue <0)
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DC GAIN  >1 or <0", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	switch(st.AwgDac)
	  {
	  case I_DAC:
	    AwgDacChan=AWG_IO::DAC_I;
	    break;
	  case Q_DAC:
	    AwgDacChan=AWG_IO::DAC_Q;
	    break;
	  case I_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_I_CORR;
	    break;
	  case Q_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_Q_CORR;
	    break;
	  }
	AWG_IO::DiagSetGain(slot,AwgDacChan,st.doubleValue);
	break;

       case UTL_RF_NH_AWG_DC_OUTPUT_CODE_TASK:
	switch(st.AwgDac)
	  {
	  case I_DAC:
	    AwgDacChan=AWG_IO::DAC_I;
	    break;
	  case Q_DAC:
	    AwgDacChan=AWG_IO::DAC_Q;
	    break;
	  case I_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_I_CORR;
	    break;
	  case Q_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_Q_CORR;
	    break;
	  }
	AWG_IO::DiagSetDC(slot,AwgDacChan,st.UnsignedValue);
	break;

      case UTL_RF_NH_AWG_OFFSET_CODE_TASK:
	switch(st.AwgDac)
	  {
	  case I_DAC:
	    AwgDacChan=AWG_IO::DAC_I;
	    break;
	  case Q_DAC:
	    AwgDacChan=AWG_IO::DAC_Q;
	    break;
	  case I_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_I_CORR;
	    break;
	  case Q_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_Q_CORR;
	    break;
	  }
	AWG_IO::DiagSetOffset(slot,AwgDacChan, st.UnsignedValue);
	break;

      case UTL_RF_NH_AWG_GAIN_CODE_TASK:
	switch(st.AwgDac)
	  {
	  case I_DAC:
	    AwgDacChan=AWG_IO::DAC_I;
	    break;
	  case Q_DAC:
	    AwgDacChan=AWG_IO::DAC_Q;
	    break;
	  case I_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_I_CORR;
	    break;
	  case Q_CORR_DAC:
	    AwgDacChan=AWG_IO::DAC_Q_CORR;
	    break;
	  }
	AWG_IO::DiagSetGain(slot,AwgDacChan,st.UnsignedValue);
	break;
     case UTL_RF_NH_AWG_DUMP_DAC_TASK:
	AWG_IO::DumpDacRegisters(slot,AWG_IO::IQ_DAC0);
	AWG_IO::DumpDacRegisters(slot,AWG_IO::CORR_DAC1);
	break;

      case UTL_RF_NH_AWG_SAMPLE_RATE_TASK:
	{
	  if(st.doubleValue<100e6 || st.doubleValue>200e6){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "AWG sample rate  <100Mhz or >200Mhz", 
			    UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	    return;
	  }
	  AWG_IO::SetSampleRate(slot,st.doubleValue);
	  
	  unsigned iRatio=st.UnsignedValue;
	  if(st.BoolValue ==false){
	    if( (iRatio >16) || (iRatio & iRatio-1) ){
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "AWG interpolationRatio cannot be > 16 and must be power of 2", 
			      UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	      return;
	    }
	  }
	  AWG_IO::SetInterpolation(slot,iRatio, st.BoolValue);
	}
	break;

      case UTL_RF_NH_AWG_MODE_TASK:
	if(st.AwgMode==NORMAL)
	  AWG_IO::SetAwgMode(slot,AWG_IO::DAC_NORMAL);
	else if(st.AwgMode==DC)
	  AWG_IO::SetAwgMode(slot,AWG_IO::DAC_DC);
	else
	  AWG_IO::SetAwgMode(slot,AWG_IO::DAC_UPCONVERSION);
	break;

      case  UTL_RF_NH_AWG_UPCONVERTER_TASK:
	{
	  AWG_IO::DAC_SELECT sel;
	  switch(st.AwgDac)
	    {      
	    case IQ_DAC:
	      sel=AWG_IO::IQ_DAC0;
	      break;
	    case IQ_CORR_DAC:
	      sel=AWG_IO::CORR_DAC1;
	      break;
	    case IQ_BOTH_DACS:
	      sel=AWG_IO::BOTH_DACS;
	      break;
	    }
	  AWG_IO::SetUpconverter(slot, sel, st.doubleValue, st.doubleValue2, AWG_IO::POS_USB);
	}
	break;

	// -----------------------------------------------------------------------
	// ---------------------------Recv Control--------------------------------
    // -----------------------------------------------------------------------
	
      case UTL_RF_NH_RECV_PATH_TASK:
	RECV_IO::SetRecvPath(slot, st.RecvGain, st.RecvDisc, st.RecvFEPath, st.RecvIFFilter, port);
	break;
      case UTL_RF_NH_RECV_DSA_TASK:
	RECV_IO::DiagSetRecvDsa(slot, st.RecvDsa, port, st.UnsignedValue);
	break;
	// -----------------------------------------------------------------------
	// ------------------------- Synth control -------------------------------
	// -----------------------------------------------------------------------    
      case UTL_RF_NH_SYNTH_PATH_TASK:
        SYN_FREQ::SetSrcFilterAndPath(slot, (unsigned)st.SynthPath);
	    break;
      case UTL_RF_NH_SYNTH_SRC_TASK:
	if(NH_STS_ERROR == SYN_FREQ::SetSrcFrequencyDiag(slot,st.UnsignedValue, st.doubleValue, st.UnsignedValue2)){
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid power level", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", UTL_VOID, __FILE__, __LINE__);
	}
	SRC_IO::SetSrcFilterMux(slot,st.doubleValue);
	break;
      case UTL_RF_NH_SYNTH_MSR_TASK:
	if(NH_STS_ERROR == SYN_FREQ::SetMsrFrequencyDiag(slot,st.UnsignedValue,st.doubleValue, st.UnsignedValue2)){
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid power level", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", UTL_VOID, __FILE__, __LINE__);
	}
	break;
      case UTL_RF_NH_SYNTH_DUT_TASK:
	logStatus("IN: UTL_RFNH_PR_NIGHTHAWK_MODULE::Write Setting DUT frequency=");
	SYN_IO::SetDDSFreq(slot,SYN_IO::DUT_REF_DDS, st.doubleValue);
	break;
      case UTL_RF_NH_SYNTH_DSA_TASK:
	SYN_IO::SetDutDsa(slot, st.UnsignedValue);
	break;
	
	// ------------------------- Read ADC Tasks ------------------------------
	// ----------------------------------------------------------------------- 
      case UTL_RF_NH_READ_SRC_ADC_TASK:
	temp=SRC_IO::GetAdc((unsigned)slot,st.SrcAdcSel,st.UnsignedValue);
	logStatus("               tempyes=0x%04x value=0x%08x",temp,st.UnsignedValue.GetScalarValue());
	st.UnsignedRetValue=temp;
	logStatus("               Src value=0x%08x",st.UnsignedValue.GetScalarValue());
	break;
      case UTL_RF_NH_READ_RECV_ADC_TASK:
	slot=(st.Port>0 && st.Port<9)?(st.Port<5)?GetNHBrickSlot(1):GetNHBrickSlot(2):-1;
	if(slot==-1)
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid port", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	port=st.Port;
	temp=RECV_IO::GetAdc((unsigned)slot,st.RecvAdcSel, (port>4)?port-4:port,st.UnsignedValue);
	st.UnsignedRetValue=temp;
	logStatus("               Recv value=0x%08x",st.UnsignedValue.GetScalarValue());
	break;
      case UTL_RF_NH_READ_SYNTH_ADC_TASK:
	temp=SYN_IO::GetAdc((unsigned)slot,st.SynthAdcSel,st.UnsignedValue);
	logStatus("               temp=0x%04x value=0x%08x",temp,st.UnsignedValue.GetScalarValue());
	st.UnsignedRetValue=temp;
	logStatus("               Synth value=0x%08x",st.UnsignedValue.GetScalarValue());
	break;
      case UTL_RF_NH_READ_AWG_ADC_TASK:
	//Can't pass RF enumeration into awgnh driver
	AWG_IO::NH_AWG_ADC_SEL awgSel;
	switch(st.AwgAdcSel)
	  {
	  case I_DAC_DC_OUT:
	    awgSel=AWG_IO::AWG_I_DAC_DC_OUT;
	    break;
	  case Q_DAC_DC_OUT:
	    awgSel=AWG_IO::AWG_Q_DAC_DC_OUT;
	    break;
	  case IQ_DAC_3V:
	    awgSel=AWG_IO::AWG_IQ_DAC_3V;
	    break;
	  case IQ_DAC_1P8V_ANLG:
	    awgSel=AWG_IO::AWG_IQ_DAC_1P8V_ANLG;
	    break;
	  case IQ_DAC_1P8V_DIG:
	    awgSel=AWG_IO::AWG_IQ_DAC_1P8V_DIG;
	    break;
	  case CORR_DAC_3V:
	    awgSel=AWG_IO::AWG_CORR_DAC_3V;
	    break;
	  case CORR_DAC_1P8V_ANLG:
	    awgSel=AWG_IO::AWG_CORR_DAC_1P8V_ANLG;
	    break;
	  case CORR_DAC_1P8V_DIG:
	    awgSel=AWG_IO::AWG_CORR_DAC_1P8V_DIG;
	    break;
	  }
	temp=AWG_IO::GetAdc((unsigned)slot,awgSel,st.UnsignedValue);
	logStatus("               temp=0x%04x value=0x%08x",temp,st.UnsignedValue.GetScalarValue());
	st.UnsignedRetValue=temp;
	logStatus("               Awg value=0x%08x",st.UnsignedValue.GetScalarValue());
	break;
	/***************************************************
	              CPE Control
	 ***************************************************/
    case UTL_RF_NH_CPE_SET_MUX_TASK:
        CPE_IO::SetCpeMux(slot, st.UnsignedValue, st.UnsignedValue2);
        break;
    case UTL_RF_NH_CPE_GET_MUX_TASK:
        st.UnsignedRetValue = CPE_IO::GetCpeMux(slot, st.UnsignedValue);
        break;
    case UTL_RF_NH_CPE_QUERY_TASK:
        st.BoolValue = CPE_IO::IsCpePresent(slot, st.UnsignedValue);
        break;
    default:
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      }
  }
};


 // ---------------------------------------------------
 //  UTL_RFNH_PR_NIGHTHAWK_UTIL
 //
 //  diagnostic driver only
 // ---------------------------------------------------
class UTL_RFNH_PR_NIGHTHAWK_UTIL : public UTL_PROPERTY_STRUCT
{
public:
  
  // constructor
  UTL_RFNH_PR_NIGHTHAWK_UTIL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
  {
  }

  // write
  void Write (const UTL_GENERIC_STRUCT& value) 
  {
    const UTL_RF_NH_UTIL_STRUCT& st = (const UTL_RF_NH_UTIL_STRUCT&)value;
    switch ( st.Task )
    {
      case UTL_RF_NH_READ_BOARD_TEMP_TASK:
      {
          double temp1 = -99.0;
          double temp2 = -99.0;
          double temp3 = -99.0;
          double temp4 = -99.0;
          int slot = GetNHBrickSlot((unsigned)st.Brick);
          switch(st.Module)
          {
            case SRC_MODULE_TEMP:
                st.Temp1 = SRC_IO::GetTemperature(slot);
                break;
            case SYNTH_MODULE_TEMP:
                break;
            case COMM_MODULE_TEMP:
                st.Temp1 = CPE_IO::GetTemperature(slot, 0);
                if (st.Temp2 != UTL_VOID)
                    st.Temp2 = CPE_IO::GetTemperature(slot, 1);
                if (st.Temp3 != UTL_VOID)
                    st.Temp3 = CPE_IO::GetTemperature(slot, 2);
                if (st.Temp4 != UTL_VOID)
                    st.Temp4 = CPE_IO::GetTemperature(slot, 3);
                break;
            case NH_BASEBOARD_TEMP:
            default:
                ReadNighthawkTemperature(slot, temp1, temp2, temp3, temp4);
                st.Temp1 = temp1;
                if (st.Temp2 != UTL_VOID)
                    st.Temp2 = temp2;
                if (st.Temp3 != UTL_VOID)
                    st.Temp3 = temp3;
                if (st.Temp4 != UTL_VOID)
                    st.Temp4 = temp4;
                break;
          }
          break;
       }
       case UTL_RF_NH_READ_CPIN_REV_TASK:
       {
          string cpinRev = ReadNighthawkCpinVer(GetNHBrickSlot((unsigned)st.Brick));
          st.CpinRev = cpinRev.c_str();
          if ( isDataviewerOn() )
            cout << "ReadNighthawkCpinRev = " << cpinRev << endl;
          break;
       }
      case UTL_RF_NH_READ_CALSTORAGE_SIZE_TASK:
        {
          unsigned calSize = ReadNighthawkCalStorageSize(GetNHBrickSlot((unsigned)st.Brick));
          st.CalStorageSize = calSize;
          if ( isDataviewerOn() )
            cout << "ReadNighthawkCalStorageSize = " << calSize << endl;
          break;
        }
      /********************** UTL_RF_NH_READ/WRITE_BOARD_INFO_TASKs ******************************/
      /*                                                                                         */
      /* These tasks handle reading/writing module info to/from the Cpin EEPROM on the baseboard */
      /* and to/from the UFM of the Source, Reciever, Digitizer and Synthesizer modules.         */
      /* Stored in the CPIn board info EEPROM are:                                               */
      /*   Nighthawk instrument info                                                             */
      /*   BaseBoard module info                                                                 */
      /*   AWG module info                                                                       */
      /*   Clock module info                                                                     */
      /*   LED module info                                                                       */
      /*******************************************************************************************/
      /************************************************************/
      /*                   Write Board Info Tasks                 */  
      /************************************************************/
      case UTL_RF_NH_WRITE_BOARD_INFO_TASK:
        {
          std::string partNum, serial, rev, err;

          int slot=GetNHBrickSlot((unsigned)st.Brick);
          if ( !using_sim && slot==-1 )
          {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Brick", UTL_VOID, NO_SITES, "Property", 
                            this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return;
          }
          
          partNum = st.PN;
          serial  = st.Serial;
          rev     = st.NHrev;
          
          if(st.Module <= SYNTH_MODULE_INFO)
		  {
              err     = WriteNighthawkBoardInfo(slot, partNum, serial, rev, st.Module);
              if(0 == err.size() && st.Module == SRC_MODULE_INFO)
			    SRC_IO::InitializeVersion(slot);
		  }
          else if(st.Module >= COMM_MODULE_INFO && st.Module <= CPE_MODULE4_INFO)
              err = CPE_IO::SetCpeModuleInfo(slot, st.Module, partNum, serial, rev);
          else
              UTL_ReportError(UTL_ERR_GENERIC_WARNING, "UTL_RF_NH_WRITE_BOARD_INFO_TASK: Invalid Module");
              return;
          
          if ( isDataviewerOn() )
          {
            if(0==err.size())
                cout << "WriteNighthawk Module Info  part num = " << partNum << "  serial = " << serial << "  rev =" <<  rev << endl;
            else
                cout << "WriteNighthawk Module Info Error: " << err << endl;
          }
          
          if(0 < err.size())
             UTL_ReportError(UTL_ERR_INVALID_PARAMETER, err.c_str(), UTL_VOID, NO_SITES, "Property", 
                   this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
          break;
        }
      /************************************************************/
      /*                   Read Board Info Tasks                  */
      /************************************************************/

      case UTL_RF_NH_READ_BOARD_INFO_TASK:
        {
          std::string partNum, serial, rev, err;

          int slot=GetNHBrickSlot((unsigned)st.Brick);
          if ( !using_sim && slot==-1 )
          {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Brick", UTL_VOID, NO_SITES, "Property", 
                            this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
            return;
          }

          if(st.Module <= SYNTH_MODULE_INFO)
              err = ReadNighthawkBoardInfo(slot, partNum, serial, rev, st.Module);
          else if(st.Module >= COMM_MODULE_INFO && st.Module <= CPE_MODULE4_INFO)
              err = CPE_IO::GetCpeModuleInfo(slot, st.Module, partNum, serial, rev);
          else
          {
              UTL_ReportError(UTL_ERR_GENERIC_WARNING, "UTL_RF_NH_READ_BOARD_INFO_TASK: Invalid Module");
              return;
          }

#if 0 //**************************************************************************************************************//
      // Bjoss - enabling this section of code will allow the driver to attempt to update module info from legacy format to new format. 
      //        Since this is somewhat dangerous it should remain disabled by default.

          std::string legacy_err = "";
          if((err.compare("ReadNighthawkBoardInfo: IdEeprom read error")==0) && st.Module >= SRC_MODULE_INFO && st.Module <= SYNTH_MODULE_INFO)
          {
            //CPLD based modules were originally programmed with non-compliant data format
            //try reading in legacy format. If sucessful, this will convert data in eeprom to new format
            
            legacy_err = RFNH_NIGHTHAWK_UTIL::ReadModuleInfoLegacy(st.Module, slot, partNum, serial, rev);
            
            if(0==legacy_err.size())
            {
                err = "";
                if ( isDataviewerOn() )
                    cout << "ReadNighthawkUnitInfo successfully converted legacy info part num = " << partNum << "  serial = " << serial << "  rev =" <<  rev << endl;
            }
            else
                err += legacy_err;
          }
#endif //****************************************************************************************************************//         
          
          if(err.size() > 0)
          {
            st.NHrev  = "";
            st.PN     = "";
            st.Serial = "";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, err.c_str());
          }
          else
          {
              st.NHrev  = rev.c_str();
              st.PN     = partNum.c_str();
              st.Serial = serial.c_str();
          }
          
          if ( isDataviewerOn() )
            cout << "ReadNighthawkUnitInfo  part num = " << partNum << "  serial = " << serial << "  rev =" <<  rev << endl;
          break;
        }
      case UTL_RF_NH_READ_PWR_STATS_TASK:
        {
          double results[12];
          unsigned pwr = ReadNighthawkPwrMonStat(GetNHBrickSlot((unsigned)st.Brick), results);
          st.Results = results;
          if ( isDataviewerOn() )
          {
            cout << "ReadNighthawkPwrMonStat = "  << endl;
            st.Results.Print();
          }
          break;
        }
      case UTL_RF_NH_WRITE_CAL_TO_FLASH_TASK:
        {     
          //bool status = false;
          std::stringstream stream;
          stream << st.fileName ;
          /*status =*/ WriteNighthawkCalfactorsToFlash((unsigned)st.Brick, stream.str() );

          break;
        }    
      case UTL_RF_NH_READ_CAL_FROM_FLASH_TASK:
        {
          //bool status = false;
          std::stringstream stream;
          stream << st.fileName ;
          /*status =*/ ReadNighthawkCalfactorsFromFlash((unsigned)st.Brick, stream.str() );

          break;
        } 
      case UTL_RF_NH_CLEAR_CAL_FROM_FLASH_TASK:
        {
          //bool status = false;
          /*status =*/ ClearNighthawkCalfactorsFromFlash((unsigned)st.Brick);

          break;
        } 
      case UTL_RF_NH_WRITE_CAL_TO_CPE_FLASH_TASK:
        {     
          //bool status = false;
          std::string err = "";
          std::stringstream stream;
          stream << st.fileName ;
          /*status =*/ CPE_IO::WriteCpeCalfactorsToFlash(GetNHBrickSlot((unsigned)st.Brick), st.Module, stream.str(), err );
          if(err.size()>0)
            printf("%s\n", err.c_str());
          break;
        }    
      case UTL_RF_NH_READ_CAL_FROM_CPE_FLASH_TASK:
        {
          //bool status = false;
          std::string err = "";
          std::stringstream stream;
          stream << st.fileName ;
          /*status =*/ CPE_IO::ReadCpeCalToFile(GetNHBrickSlot((unsigned)st.Brick), st.Module, stream.str(), err);
          if(err.size()>0)
            printf("%s\n", err.c_str());
          break;
        } 
      case UTL_RF_NH_CLEAR_CAL_FROM_CPE_FLASH_TASK:
        {
          //bool status = false;
          std::string err = "";
          /*status =*/ CPE_IO::ClearCpeCalfactorsFromFlash(GetNHBrickSlot((unsigned)st.Brick), st.Module, err);
          break;
        } 
      default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
    }

  }
};
/****************************************************
 *  UTL_RFNH_PR_NH_AWG_DIAG_CONTROL
 *
 *  diagnostic driver only
 ****************************************************/
class UTL_RFNH_PR_NH_AWG_DIAG_CONTROL : public UTL_PROPERTY_STRUCT
{
public:
  
  // constructor
  UTL_RFNH_PR_NH_AWG_DIAG_CONTROL(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
    UTL_PROPERTY_STRUCT(property_id, description) 
  {
  }
  
  // write
  void Write (const UTL_GENERIC_STRUCT& value) 
  {
    const UTL_RF_NH_AWG_DIAG_STRUCT& st = (const UTL_RF_NH_AWG_DIAG_STRUCT&)value;
    unsigned slot=GetNHBrickSlot((unsigned)st.Brick);
    AWG_IO::MARKER_SEL marker;
    switch(st.Marker)
      {
      case DSP_MARKER_1:
	marker=AWG_IO::MARKER_1;
	break;
      case DSP_MARKER_2:
	marker=AWG_IO::MARKER_2;
	break;
      case DSP_MARKER_ALL:
	marker=AWG_IO::MARKER_ALL;
	break;
      }
    switch ( st.Task )
      {
      case UTL_RF_NH_LOAD_MARKER:
	{
	  if(st.Data==UTL_VOID){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data cannot be UTL_VOID", UTL_VOID, NO_SITES, 
			    "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	    return;
	  }
	  unsigned data[4]={0};
	  unsigned numPoints=st.Data.GetSize() >= 4 ? 4 :st.Data.GetSize();
	  for(unsigned i=0; i<numPoints; i++) 
	      data[i]=st.Data[i];

	  AWG_IO::LoadMarker(slot,marker,data,numPoints, st.Bool.GetScalarValue());
	}
	break;
      case UTL_RF_NH_CLEAR_MARKER:
	  if(st.Marker==UTL_VOID){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Marker not specified", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	    return;
	  }
	  AWG_IO::ClearMarker(slot, marker);
	break;
      case UTL_RF_NH_ENABLE_MARKER:
	  if(st.Marker==UTL_VOID){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Marker not specified", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	    return;
	  }
	  AWG_IO::EnableMarker(slot,marker,true);
	break;
      case UTL_RF_NH_DISABLE_MARKER:
	  if(st.Marker==UTL_VOID){
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Marker not specified", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	    return;
	  }
	  AWG_IO::EnableMarker(slot,marker,false);
	break;
      default:
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      }
  }
};


// ----------------------------------------------------------------------- 
// RF32_DRIVER
//
//  RF32_DRIVER::RegisterDiagProperties()
// ----------------------------------------------------------------------- 
void RFNH_DRIVER::RegisterDiagProperties (int maxChannels)
{
  // debug
  logStatus("IN: RegisterDiagProperties()");

  // register properties
  RegisterProperty (new UTL_RFNH_PR_REGISTER   (UTL_RF_PR_REGISTER,  
						(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty (new UTL_RFNH_PR_NIGHTHAWK_MODULE (UTL_RF_PR_NIGHTHAWK_MODULE,
						      (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty (new UTL_RFNH_PR_NIGHTHAWK_IO  (UTL_RF_PR_NIGHTHAWK_IO, 
					 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty (new UTL_RFNH_PR_NIGHTHAWK_UTIL  (UTL_RF_PR_NIGHTHAWK_UTIL, 
					 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty (new UTL_RFNH_PR_NH_AWG_DIAG_CONTROL  (UTL_RF_PR_NH_AWG_DIAG_CONTROL, 
					 (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_VALIDATE)));

}






