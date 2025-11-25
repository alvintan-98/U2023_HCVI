//#include "DiagCommonSupport.h"
#include "Generator.h"

void Generator_Reset(IntS GpibAddr)
{
	char buf[256] = "";

	GpibTalk(GpibAddr, "*IDN?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 30);
	printf("*****Initialize: %s *******\n", buf);

    IntS status = GpibTalk(GpibAddr, "*RST");
	StiIDriver::WaitmSec(1);
	status = GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);   //uses read to wait

	return;
}

void Generator_Set_RF_State(IntS GpibAddr, BoolS RFState)
{

	char buf[256] = "";

	if (RFState)
	{
        GpibTalk(GpibAddr, "OUTPut:STAT ON");
	}
	else
	{
        GpibTalk(GpibAddr, "OUTPut:STAT OFF");
	}

	StiIDriver::WaitmSec(1);
	GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);
}
/*
void Generator_Set_RF_State(IntS GpibAddr, BoolS RFState, int ScrNum = 1)
{
  	StringS Cmd1 = "OUTPut:STAT ON";
   	StringS Cmd2 = "OUTPut:STAT OFF";
  if(ScrNum == 2)
  {
     Cmd1 = "OUTPut2:STAT ON";
     Cmd2 = "OUTPut2:STAT OFF";
  }
  
	char buf[256] = "";

	if (RFState)
	{
        GpibTalk(GpibAddr, Cmd1);
	}
	else
	{
        GpibTalk(GpibAddr, Cmd2);
	}

	StiIDriver::WaitmSec(1);
	GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);
}*/

void Generator_Set_Ref(IntS GpibAddr, BoolS Ref_10MHz)  // True = Internal
					                // False =External
{

	char buf[256] = "";

	if (Ref_10MHz)
	{
        GpibTalk(GpibAddr, ":SOUR:ROSC:SOUR INT");
	}
	else
	{
        GpibTalk(GpibAddr, ":SOUR:ROSC:SOUR EXT");
	}

	StiIDriver::WaitmSec(1);
	GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);
}



void Generator_Set_Freq(IntS GpibAddr, FloatS Freq)
{
	StringS Cmd1 = "SOURce:FREQ ";
  
	char buf[256];

	GpibTalk(GpibAddr, Cmd1 + Freq.GetText());
	StiIDriver::WaitmSec(1);

	GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);   //uses read to wait

	return;
}

void Generator_Set_Freq_Double(IntS GpibAddr, double Freq)
{
	StringS Cmd1 = "SOURce:FREQ ";
  
	char buf[256];
  sprintf(buf,"SOURce:FREQ %f",Freq); 
	GpibTalk(GpibAddr, buf);
	StiIDriver::WaitmSec(1);

	GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);   //uses read to wait

	return;
}
/*
void Generator_Set_Freq(IntS GpibAddr, FloatS Freq, int ScrNum = 1)
{
	StringS Cmd1 = "SOURce:FREQ ";
  if(ScrNum ==2)
  {
     Cmd1 = "SOURce2:FREQ ";
  }
	char buf[256];

	GpibTalk(GpibAddr, Cmd1 + Freq.GetText());
	StiIDriver::WaitmSec(1);

	GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);   //uses read to wait

	return;
}*/

void Generator_Set_Level(IntS GpibAddr, FloatS Level)
{
	StringS Cmd1 = "SOURce:POW:LEV ";
	StringS Cmd2 = "dBm";

	char buf[256];

	GpibTalk(GpibAddr, Cmd1 + Level.GetText() + Cmd2);
	StiIDriver::WaitmSec(1);

	GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);   //uses read to wait

	return;
}
/*
void Generator_Set_Level(IntS GpibAddr, FloatS Level, int ScrNum=1)
{
	StringS Cmd1 = "SOURce:POW:LEV ";
	StringS Cmd2 = "dBm";
  if(ScrNum ==2)
  {
     Cmd1 = "SOURce2:POW:LEV ";
  }


	char buf[256];

	GpibTalk(GpibAddr, Cmd1 + Level.GetText() + Cmd2);
	StiIDriver::WaitmSec(1);

	GpibTalk(GpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(GpibAddr, buf, 255);   //uses read to wait

	return;
}*/
