/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "rfVectorTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

FILE * fNum =NULL;
double freqs[1000];

unsigned short vectorFreqCount;
int ReadVectorCalFreqs(void);
BOOL writeToFile;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	float rl[2],result;
	float sparam[8];
	RF_PORT port,port1,port2;
	int portModeVar;
	double freq;


	char tName[200];
	char str[200];

	int i;
	static int p=0;
	int res;
	BOOL allPorts,openLoad,shortLoad,ohmLoad,funkyLoad,thru,pad3dB,sparamTest;

	struct tm *newtime;time_t aclock;

        tm t;
	time( &aclock );                 /* Get time in seconds */
	newtime = localtime_t( &aclock, &t );  /* Convert time to struct */
	/* tm form */

	writeToFile =tester->GetModeVarBool("writeToFile");
	allPorts =tester->GetModeVarBool("allPorts");
	portModeVar = tester->GetModeVarInt("port");
	openLoad = tester->GetModeVarBool("open");
	shortLoad = tester->GetModeVarBool("short");
	ohmLoad = tester->GetModeVarBool("load");
	funkyLoad = tester->GetModeVarBool("funky");
	thru = tester->GetModeVarBool("thru");
	pad3dB = tester->GetModeVarBool("3dB Pad");
	sparamTest = tester->GetModeVarBool("sparam");
//	funkyLoad = 1;
//	pad3dB = 0;



	ReadVectorCalFreqs();

	if (!allPorts)
	{
		p = portModeVar-1;
	}
	
	if (sparamTest)
	{
		if ( p == 0 || p == 2 || p == 4 || p == 6 ) 
		{
			port1 = RF_PORT(p);
			port2 = RF_PORT(p+1);
		}
		else
		{
			port1 = RF_PORT(p);
			port2 = RF_PORT(p-1);
		}
	}

	port = RF_PORT(p);
	if (writeToFile)
	{	
		if (fNum == NULL)
		{
			sprintf(str,"vectorCkData_%02i_%02i_%02i_%02i_%02i_%02i.txt",newtime->tm_mon+1,newtime->tm_mday,newtime->tm_year,newtime->tm_hour,newtime->tm_min,newtime->tm_sec);
			fNum = fopen(str,"w");
			TraceMessage("File Opened");
		}
	}
	else
	{
		if (fNum != NULL)
		{
			fclose(fNum);
			fNum = NULL;
			
			TraceMessage("File Closed");
		}

	}

	if (ohmLoad)
	{
		if ( openLoad || shortLoad || funkyLoad || allPorts || thru || pad3dB)
		{
			sprintf(str,"Install 50 OHM Load on Port %d\n\n",p+1);
			res = tester->PromptBox (str, PB_YESNO);
		}
		else
		{
			res = PBR_YES;
		}
		if (res == PBR_YES)
		{
			for ( i = 0; i < vectorFreqCount; i++)
			{																											
				freq = freqs[i];
			
				rf->MeasureReturnLossSetup(port,-10.0,freq);
				WaitmSec(100);
				rf->MeasureReturnLoss(port,RF_RLDB,rl);
				sprintf(tName,"50 OHM Load Magnitude @ %9.4lf, MHz" ,freq/1e6);
				tester->DLog(AUTONUM,tName,rl[0],-1.1,1.1,U_NULL);
				sprintf(tName,"50 OHM Load Phase     @ %9.4lf, MHz" ,freq/1e6);
				tester->DLog(AUTONUM,tName,rl[1],-180,180,U_NULL);
				if (writeToFile)
				{	
					sprintf(tName, "Port%1d       %6.0f MHz 50Ohm Load  %9.4f %9.4f",p+1,freq/1e6,rl[0], rl[1]);
					fprintf(fNum,"%s\n",tName);
				}
			}
			if (sparamTest)
			{
				for ( i = 0; i < vectorFreqCount; i++)
				{
					freq = freqs[i];
					rf->MeasureSparamSetup(port1,port2,-10.0,freq,0.0);
					WaitmSec(100);
					rf->MeasureSparam(sparam);
					sprintf(tName,"50 OHM Load S11 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[0],U_NULL);
					sprintf(tName,"50 OHM Load S11 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[1],U_NULL);
					sprintf(tName,"50 OHM Load S12 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[2],U_NULL);
					sprintf(tName,"50 OHM Load S12 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[3],U_NULL);
					sprintf(tName,"50 OHM Load S21 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[4],U_NULL);
					sprintf(tName,"50 OHM Load S21 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[5],U_NULL);
					sprintf(tName,"50 OHM Load S22 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[6],U_NULL);
					sprintf(tName,"50 OHM Load S22 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[7],U_NULL);
					if (writeToFile)
					{	
						sprintf(tName, "Port%1d-Port%1d %6.0f MHz 50Ohm Load  %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f",p+1,p+2,freq/1e6,sparam[0], sparam[1], sparam[2], sparam[3], sparam[4], sparam[5], sparam[6], sparam[7]);
						fprintf(fNum,"%s\n",tName);
					}
				}
			}
		}
	}
	if (openLoad)
	{
		if ( ohmLoad || shortLoad || funkyLoad || allPorts || thru || pad3dB)
		{
			sprintf(str,"Install Open on Port %d\n\n",p+1);
			res = tester->PromptBox (str, PB_YESNO);
		}
		else
		{
			res = PBR_YES;
		}
		if (res == PBR_YES)
		{
			for ( i = 0; i < vectorFreqCount; i++)
			{																											
				freq = freqs[i];
				rf->MeasureReturnLossSetup(port,-0.0,freq);
				WaitmSec(100);
				rf->MeasureReturnLoss(port,RF_RLDB,rl);
				sprintf(tName,"Open Magnitude @ %9.4lf, MHz" ,freq/1e6);
				tester->DLog(AUTONUM,tName,rl[0],-1.1,1.1,U_NULL);
				sprintf(tName,"Open Load Phase     @ %9.4lf, MHz" ,freq/1e6);
				tester->DLog(AUTONUM,tName,rl[1],-180,180,U_NULL);
				if (writeToFile)
				{	
					sprintf(tName, "Port%1d       %6.0f MHz Open  Load  %9.4f %9.4f",p+1,freq/1e6,rl[0], rl[1]);
					fprintf(fNum,"%s\n",tName);
				}
			}
			if (sparamTest)
			{
				for ( i = 0; i < vectorFreqCount; i++)
				{
					freq = freqs[i];
					rf->MeasureSparamSetup(port1,port2,-10.0,freq,0.0);
					WaitmSec(100);
					rf->MeasureSparam(sparam);
					sprintf(tName,"Open Load S11 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[0],-8.0,-3.0,U_NULL);
					sprintf(tName,"Open Load S11 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[1],-180,180,U_NULL);
					sprintf(tName,"Open Load S12 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[2],-8.0,-3.0,U_NULL);
					sprintf(tName,"Open Load S12 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[3],-180,180,U_NULL);
					sprintf(tName,"Open Load S21 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[4],-8.0,-3.0,U_NULL);
					sprintf(tName,"Open Load S21 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[5],-180,180,U_NULL);
					sprintf(tName,"Open Load S22 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[6],-8.0,-3.0,U_NULL);
					sprintf(tName,"Open Load S22 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[7],-180,180,U_NULL);
					if (writeToFile)
					{	
						sprintf(tName, "Port%1d-Port%1d %6.0f MHz Open  Load  %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f",p+1,p+2,freq/1e6,sparam[0], sparam[1], sparam[2], sparam[3], sparam[4], sparam[5], sparam[6], sparam[7]);
						fprintf(fNum,"%s\n",tName);
					}
				}
			}	
		}
	}
	if (shortLoad)
	{
		if ( ohmLoad || openLoad || funkyLoad || allPorts || thru || pad3dB)
		{
			sprintf(str,"Install Short Load on Port %d\n\n",p+1);
			res = tester->PromptBox (str, PB_YESNO);
		}
		else
		{
			res = PBR_YES;
		}
		if (res == PBR_YES)
		{
			for ( i = 0; i < vectorFreqCount; i++)
			{																											
				freq = freqs[i];
				rf->MeasureReturnLossSetup(port,-10.0,freq);
				WaitmSec(100);
				rf->MeasureReturnLoss(port,RF_RLDB,rl);
				sprintf(tName,"Short Magnitude @ %9.4lf, MHz" ,freq/1e6);
				tester->DLog(AUTONUM,tName,rl[0],-1.1,1.1,U_NULL);
				sprintf(tName,"Short Phase     @ %9.4lf, MHz" ,freq/1e6);
				tester->DLog(AUTONUM,tName,rl[1],-180,180,U_NULL);
				if (writeToFile)
				{	
					sprintf(tName, "Port%1d       %6.0f MHz Short Load  %9.4f %9.4f",p+1,freq/1e6,rl[0], rl[1]);
					fprintf(fNum,"%s\n",tName);
				}
			}
			if (sparamTest)
			{
				for ( i = 0; i < vectorFreqCount; i++)
				{
					freq = freqs[i];
					rf->MeasureSparamSetup(port1,port2,-10.0,freq,0.0);
					WaitmSec(100);
					rf->MeasureSparam(sparam);
					sprintf(tName,"Short Load S11 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[0],-8.0,-3.0,U_NULL);
					sprintf(tName,"Short Load S11 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[1],-180,180,U_NULL);
					sprintf(tName,"Short Load S12 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[2],-8.0,-3.0,U_NULL);
					sprintf(tName,"Short Load S12 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[3],-180,180,U_NULL);
					sprintf(tName,"Short Load S21 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[4],-8.0,-3.0,U_NULL);
					sprintf(tName,"Short Load S21 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[5],-180,180,U_NULL);
					sprintf(tName,"Short Load S22 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[6],-8.0,-3.0,U_NULL);
					sprintf(tName,"Short Load S22 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[7],-180,180,U_NULL);
					if (writeToFile)
					{	
						sprintf(tName, "Port%1d-Port%1d %6.0f MHz Short Load  %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f",p+1,p+2,freq/1e6,sparam[0], sparam[1], sparam[2], sparam[3], sparam[4], sparam[5], sparam[6], sparam[7]);
						fprintf(fNum,"%s\n",tName);
					}
				}
			}
		}
	}

  
	
	if (funkyLoad)
	{
		if ( ohmLoad || openLoad || shortLoad || allPorts || thru || pad3dB)
		{
			sprintf(str,"Install Funky Load on Port %d\n\n",p+1);
			res = tester->PromptBox (str, PB_YESNO);
		}
		else
		{
			res = PBR_YES;
		} 
		port = (RF_PORT)p;
	
		if (res == PBR_YES)
		{
			for ( i = 0; i < vectorFreqCount; i++)
			{																											
				freq = freqs[i];
				rf->MeasureReturnLossSetup(port,-10.0,freq);
				WaitmSec(100);
				rf->MeasureReturnLoss(port,RF_RLDB,rl);
				sprintf(tName,"Funky Load Magnitude @ %9.4lf, MHz" ,freq/1e6);
				tester->DLog(AUTONUM,tName,rl[0],-8.0,-3.0,U_NULL);
				sprintf(tName,"Funky Load Phase     @ %9.4lf, MHz" ,freq/1e6);
				tester->DLog(AUTONUM,tName,rl[1],-180,180,U_NULL);
				if (writeToFile)
				{	
					sprintf(tName, "Port%1d       %6.0f MHz Funky Load  %9.4f %9.4f",p+1,freq/1e6,rl[0], rl[1]);
					fprintf(fNum,"%s\n",tName);
				}
			}
			if (sparamTest)
			{
				for ( i = 0; i < vectorFreqCount; i++)
				{
					freq = freqs[i];
					rf->MeasureSparamSetup(port1,port2,-10.0,freq,0.0);
					WaitmSec(100);
					rf->MeasureSparam(sparam);
					sprintf(tName,"Funky Load S11 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[0],-8.0,-3.0,U_NULL);
					sprintf(tName,"Funky Load S11 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[1],-180,180,U_NULL);
					sprintf(tName,"Funky Load S12 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[2],-8.0,-3.0,U_NULL);
					sprintf(tName,"Funky Load S12 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[3],-180,180,U_NULL);
					sprintf(tName,"Funky Load S21 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[4],-8.0,-3.0,U_NULL);
					sprintf(tName,"Funky Load S21 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[5],-180,180,U_NULL);
					sprintf(tName,"Funky Load S22 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[6],-8.0,-3.0,U_NULL);
					sprintf(tName,"Funky Load S22 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[7],-180,180,U_NULL);
					if (writeToFile)
					{	
						sprintf(tName, "Port%1d-Port%1d %6.0f MHz Funky Load  %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f",p+1,p+2,freq/1e6,sparam[0], sparam[1], sparam[2], sparam[3], sparam[4], sparam[5], sparam[6], sparam[7]);
						fprintf(fNum,"%s\n",tName);
					}
				}
			}

		}
	}


	if (thru)
	{
		if ( p == 0 || p == 2 || p == 4 || p == 6 ) 
		{
			if ( funkyLoad || ohmLoad || openLoad || shortLoad || allPorts  || pad3dB)
			{
				sprintf(str,"Install Thru Between Port %d and Port %d\n\n",p+1,p+2);
				res = tester->PromptBox (str, PB_YESNO);
			}
			else
			{
				res = PBR_YES;
			} 
			port1 = (RF_PORT)p;
			port2 = (RF_PORT)(p+1);
	
			if (res == PBR_YES)
			{
				for ( i = 0; i < vectorFreqCount; i++)
				{																											
					freq = freqs[i];
					rf->MeasureSparamSetup(port1,port2,-10.0,freq,0.0);
					WaitmSec(100);
					rf->MeasureSparam(sparam);
					sprintf(tName,"Thru S11 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[0],-8.0,-3.0,U_NULL);
					sprintf(tName,"Thru S11 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[1],-180,180,U_NULL);
					sprintf(tName,"Thru S21 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[2],-8.0,-3.0,U_NULL);
					sprintf(tName,"Thru S21 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[3],-180,180,U_NULL);
					sprintf(tName,"Thru S12 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[4],-8.0,-3.0,U_NULL);
					sprintf(tName,"Thru S12 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[5],-180,180,U_NULL);
					sprintf(tName,"Thru S22 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[6],-8.0,-3.0,U_NULL);
					sprintf(tName,"Thru S22 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[7],-180,180,U_NULL);
					if (writeToFile)
					{	
						sprintf(tName, "Port%1d-Port%1d %6.0f MHz Thru        %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f",p+1,p+2,freq/1e6,sparam[0], sparam[1], sparam[2], sparam[3], sparam[4], sparam[5], sparam[6], sparam[7]);
						fprintf(fNum,"%s\n",tName);
					}
				}
			}
		}
	}
	if (pad3dB)
	{
		if ( p == 0 || p == 2 || p == 4 || p == 6 ) 
		{
			if ( funkyLoad || ohmLoad || openLoad || shortLoad || allPorts  || thru)
			{
				sprintf(str,"Install 3db Pad Between Port %d and Port %d\n\n",p+1,p+2);
				res = tester->PromptBox (str, PB_YESNO);
			}
			else
			{
				res = PBR_YES;
			} 
			port1 = (RF_PORT)p;
			port2 = (RF_PORT)(p+1);
	
			if (res == PBR_YES)
			{
				for ( i = 0; i < vectorFreqCount; i++)
				{																											
					freq = freqs[i];
					// measure 3dB pad scalar
				//	rf->Source(RF_PORT1,-10.0,freq);
				//	rf->Source(RF_PORT8,-100.0,freq);
				//	rf->MeasureSetup(RF_PORT2,-10.0,freq,RF_125KLPF,RF_SCALAR);
				//	WaitmSec(100);
				//	result = rf->Measure(RF_PORT2);
				//	result = result + 10.0;
					rf->MeasureSparamSetup(port1,port2,-10.0,freq,0.0);
					WaitmSec(100);
					rf->MeasureSparam(sparam);
					sprintf(tName,"3db Pad S11 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[0],U_NULL);
					sprintf(tName,"3db Pad S11 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[1],U_NULL);
					sprintf(tName,"3db Pad S21 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[2],U_NULL);
					sprintf(tName,"3db Pad S21 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[3],U_NULL);
					sprintf(tName,"3db Pad S12 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[4],U_NULL);
					sprintf(tName,"3db Pad S12 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[5],U_NULL);
					sprintf(tName,"3db Pad S22 Magnitude @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[6],U_NULL);
					sprintf(tName,"3db Pad S22 Phase     @ %9.4lf, MHz" ,freq/1e6);
					tester->DLog(AUTONUM,tName,sparam[7],U_NULL);
					if (writeToFile)
					{	
						sprintf(tName, "Port%1d-Port%1d %6.0f MHz 3dB Pad  %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f %9.4f",p+1,p+2,freq/1e6,sparam[0], sparam[1], sparam[2], sparam[3], sparam[4], sparam[5], sparam[6], sparam[7]);
						fprintf(fNum,"%s\n",tName);
					}
				}
			}
		}
	}

	if (allPorts)
	{
		p++;
		if (p == 8 )
			p = 0;
	}
	else
	{
		p = 0;
	}
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
	if (fNum != NULL)
	{
		fclose(fNum);
		fNum = NULL;
		TraceMessage("File Closed");
	}
}





int ReadVectorCalFreqs(void)
{
	
	FILE		*fil;
	unsigned	numFreqs = 0;
	double		value;
	
	char		*fname = "VectorCalFreq.rf";
	char		*noOpen = "Cannot Open RF Vector Freqs File.";
	char		inLine[40];
	char		buf[255];
	
	// Read CAL Directive File HERE into freqs array!
	if((fil = fopen(GetSysPath(fname,buf),"r")) == NULL)
	{
		TraceMessage (noOpen);
		return -1;
	}

	rewind(fil);
	while(fgets(inLine,80,fil))
	{
		if(sscanf(inLine,"%lf",&value) != 1)
		{	
			continue;
		}
		
		freqs[numFreqs] = value;
		
		numFreqs++;
	}
	fclose(fil);
	
	vectorFreqCount = numFreqs;

	return 0;
}
