#include "Generator.h"
#include "stdio.h"

void Generator_Reset(IntS GpibAddr)
{
	StringS buf;

	GPIB.Talk(GpibAddr, "*IDN?");
	TIME.Wait(1);
	buf = GPIB.Listen(GpibAddr);
  
	printf("*****Initialize: %s *******\n", ((std::string)buf).c_str());

   GPIB.Talk(GpibAddr, "*RST");
	TIME.Wait(1);
	 GPIB.Talk(GpibAddr, "*OPC?");
	TIME.Wait(1);
	buf = GPIB.Listen(GpibAddr);   //uses read to wait

	return;
}

void Generator_Set_RF_State(IntS GpibAddr, BoolS RFState)
{

	StringS buf;

	if (RFState)
	{
        GPIB.Talk(GpibAddr, "OUTPut:STAT ON");
	}
	else
	{
        GPIB.Talk(GpibAddr, "OUTPut:STAT OFF");
	}

	TIME.Wait(1);
	GPIB.Talk(GpibAddr, "*OPC?");
	TIME.Wait(1);
	buf = GPIB.Listen(GpibAddr );
}

void Generator_Set_Ref(IntS GpibAddr, BoolS Ref_10MHz)  // True = Internal
														// False = External
{

	StringS buf;

	if (Ref_10MHz)
	{
        GPIB.Talk(GpibAddr, ":SOUR:ROSC:SOUR INT");
	}
	else
	{
        GPIB.Talk(GpibAddr, ":SOUR:ROSC:SOUR EXT");
	}

	TIME.Wait(1);
	GPIB.Talk(GpibAddr, "*OPC?");
	TIME.Wait(1);
 buf = 	GPIB.Listen(GpibAddr);
}



void Generator_Set_Freq(IntS GpibAddr, FloatS Freq)
{
	StringS Cmd1 = "SOURce:FREQ ";

	StringS  buf;

	GPIB.Talk(GpibAddr, Cmd1 + Freq.GetText());
	TIME.Wait(10msec);
	GPIB.Talk(GpibAddr, "*OPC?");
	TIME.Wait(10msec);
	buf = GPIB.Listen(GpibAddr);   //uses read to wait

	return;
}

void Generator_Set_Level(IntS GpibAddr, FloatS Level)
{
	StringS Cmd1 = "SOURce:POW:LEV ";
	StringS Cmd2 = "dBm";

	StringS buf;

	GPIB.Talk(GpibAddr, Cmd1 + Level.GetText() + Cmd2);
	TIME.Wait(10msec);

	GPIB.Talk(GpibAddr, "*OPC?");
	TIME.Wait(10msec);
	buf = GPIB.Listen(GpibAddr );   //uses read to wait

	return;
}


