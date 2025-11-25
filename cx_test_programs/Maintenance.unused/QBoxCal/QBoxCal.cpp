/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "QBoxCal.h"

#ifndef WIN32
#include "SystemInit.h"
#endif

#include "Rf16/Rf16IDriver.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

double QBoxFreqs[1000];
int numQBoxFreqs;

int ReadQBoxCalFreqs(void);
void writeQBoxFactors(void);
void writeQBoxErrorTerms(void);
int findQBoxErrorTermIndex(double freq);
int findQBoxCalFactorIndex(double freq);

s_qBoxPortCals qBoxCalFactors[100];
s_qBoxErrorTerms qBoxErrorTerms[100];

static int g_passFlag;
unsigned long * abortFlag = NULL;
BOOL runStatus = TRUE;

char *qPorts[3] = {"18","19","21"};
char *qPath[4] = {"THRU","AMPS","PCS","IMT"};

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
	rf16->BoardInit(100);
	numQBoxFreqs = ReadQBoxCalFreqs();
	rf16->SetQBoxFrequencyCount (0);
	runStatus = TRUE;

}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

CCV_STATE CheckCalVerify(int slot,VERIFY_TYPE type) 
{   // Test Execution Thread.
	g_passFlag = TRUE;
   
    numQBoxFreqs = ReadQBoxCalFreqs();
	rf16->SetQBoxFrequencyCount (0);

    SourceCalibrationParams(QBOX_PORT18,RF16_PORT1);
    SourceCalibrationParams(QBOX_PORT19,RF16_PORT3);
    SourceCalibrationParams(QBOX_PORT21,RF16_PORT5);
    MeasureCalibrationParams(QBOX_PORT18,RF16_PORT1);
    MeasureCalibrationParams(QBOX_PORT19,RF16_PORT3);
    MeasureCalibrationParams(QBOX_PORT21,RF16_PORT5);
    ReturnLossCalibrationParams(QBOX_PORT18);
    ReturnLossCalibrationParams(QBOX_PORT19);
    ReturnLossCalibrationParams(QBOX_PORT21);
  	return g_passFlag ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.

    return CheckCalVerify(0, CCV_CALIBRATION);

}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	Rf16WriteQBoxCalFile();
	
	return g_passFlag ? CCV_PASSED : CCV_FAILED;
}

int ReadQBoxCalFreqs(void)
{
#define MIN_FREQ 50e6
	
	FILE		*fil;
	unsigned	numFreqs = 0;
	double		value;
	char		*fname = "QBoxCalFreq.sti";
	char		*noOpen = "Cannot Open QBox Freqs File.";
	char		inLine[40];
	char		str[50];
	char		buffer[512];		
	
	// Read CAL Directive File HERE into freqs array!
	if((fil = fopen(tester->GetSysPath(fname,buffer),"r")) == NULL)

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
		if (value < MIN_FREQ)
		{
			sprintf(str,"%6.3lf MHz too low for Vector Calibration Min. Frequency is %6.3lf MHz",value/1e6,MIN_FREQ/1e6);
			TraceMessage(str);
		}
		else
		{
			QBoxFreqs[numFreqs] = value;
			numFreqs++;
		}
	}
	fclose(fil);
	
	return numFreqs;
}

 


QBOX_PATH getPath(const char * modeStr)
{
	if (!strcmp(modeStr,"THRU"))
	{
		return QBOX_THRU;
	}
	else if(!strcmp(modeStr,"AMPS"))
	{
		return QBOX_AMPS;
	}
	else if(!strcmp(modeStr,"PCS"))
	{
		return QBOX_PCS;
	}
	else if(!strcmp(modeStr,"IMT"))
	{
		return (QBOX_IMT);
	}
	else
	{
		return (QBOX_OFF);
	}
}


QBOX_PORT getPort(int port)
{
	if( port == 18)
	{
		return QBOX_PORT18;
	}
	else if( port == 19)
	{
		return QBOX_PORT19;
	}
	else if( port == 21)
	{
		return QBOX_PORT21;
	}
	else
	{
		return (QBOX_NONE);
	}
}


void writeQBoxFactors(void)
{

	FILE *fd;
	int port, j;
	char fileName[128];


#ifndef WIN32
	char dir[256];
	EnvisionGetCalibrationDir(dir);
	sprintf (fileName, "%s%s",dir, "qBoxCalFactors");
#else
	char buffer[512];
	sprintf (fileName,"%s.sti", tester->GetSysPath("qBoxCalFactors",buffer));
#endif
	
	fd = fopen (fileName, "w");
	if (fd == NULL)
	{
		printf("File %s cannot be opened for write\n", fileName);
		return;
	}
	
	fprintf (fd, "QPort    Frequency       Source       Thru         AMPS         PCS          IMT   Thru/Refl     AMPS/Refl     PCS/Refl      IMT/Refl\n");
	
	for (port = 0; port < 3; port++)
	{
			
		for (j = 0; j < numQBoxFreqs; j++)
		{	
			fprintf (fd, " %s     %12.1lf %12.6f %12.6f %12.6f %12.6f %12.6f ", 
			qPorts[port], qBoxCalFactors[j].frequency,
			qBoxCalFactors[j].ports[port].sourceFactor, qBoxCalFactors[j].ports[port].measureFactors[0],
			qBoxCalFactors[j].ports[port].measureFactors[1], qBoxCalFactors[j].ports[port].measureFactors[2],
			qBoxCalFactors[j].ports[port].measureFactors[3]);
			fprintf (fd, " %12.6f %12.6f %12.6f %12.6f %12.6f\n", 
			qBoxCalFactors[j].ports[port].couplerFactors[0],
			qBoxCalFactors[j].ports[port].couplerFactors[1], qBoxCalFactors[j].ports[port].couplerFactors[2],
			qBoxCalFactors[j].ports[port].couplerFactors[3]);
		}
	}	
	
	fclose (fd);
}


void writeQBoxErrorTerms(void)
{

	FILE *fd;
	int port, j;
	char fileName[128];


#ifndef WIN32
	char dir[256];
	EnvisionGetCalibrationDir(dir);
	sprintf (fileName, "%s%s",dir, "qBoxErrorTerms");
#else
	char buffer[512];		
	sprintf (fileName, "%s.sti",tester->GetSysPath("qBoxErrorTerms",buffer));
#endif
	
	fd = fopen (fileName, "w");
	if (fd == NULL)
	{
		printf("File %s cannot be opened for write\n", fileName);
		return;
	}

	
	fprintf (fd, "Q Port  Frequency      e00          e10e01       e11\n");
	
	for (port = 0; port < 3; port++)
	{
		for (j = 0; j < numQBoxFreqs; j++) 
		{	
		//	fprintf (fd, " %s    %12.1lf   %12.6f %12.6f %12.6f %12.6f %12.6f %12.6f \n", 
			fprintf (fd, " %s    %12.1lf      %12.6f %12.6f %12.6f \n", 
			qPorts[port], qBoxErrorTerms[j].frequency, 
			qBoxErrorTerms[j].ports[port].e00.real,
		//	qBoxErrorTerms[j].ports[port].e00.imag,
			qBoxErrorTerms[j].ports[port].e10e01.real,
		//	qBoxErrorTerms[j].ports[port].e10e01.imag,
			qBoxErrorTerms[j].ports[port].e11.real);
		//	qBoxErrorTerms[j].ports[port].e11.imag);
		}
	}	
	
	fclose (fd);


}


int findQBoxErrorTermIndex(double freq)
{
	int index,i;

	index = -1;

	for (i = 0 ; i < numQBoxFreqs ; i++)
	{
		if (qBoxErrorTerms[i].frequency == freq)
		{
			index = i;
		}
	}	

	return index;

}

int findQBoxCalFactorIndex(double freq)
{
	int index,i;

	index = -1;

	for (i = 0 ; i < numQBoxFreqs ; i++)
	{
		if (qBoxCalFactors[i].frequency == freq)
		{
			index = i;
		}
	}	

	return index;

}


void readQBoxFactors(void)
{

	FILE *fd;
	int port, j;
	char fileName[128];
	char line[101];

#ifndef WIN32
	char dir[256];
	EnvisionGetCalibrationDir(dir);
	sprintf (fileName, "%s%s",dir, "qBoxCalFactors");
#else
	char		buffer[512];		
	sprintf (fileName,"%s.sti", tester->GetSysPath("qBoxCalFactors",buffer));
#endif
	
	fd = fopen (fileName, "r");
	if (fd == NULL)
	{
		printf("File %s cannot be opened for read\n", fileName);
		return;
	}
	
	fgets(line,100,fd);
	
	for (port = 0; port < 3; port++)
	{
			
		for (j = 0; j < numQBoxFreqs; j++)
		{	
			fgets(line,100,fd);
				
			fprintf (fd, " %s     %12.1lf %12.6f %12.6f %12.6f %12.6f %12.6f ", 
			qPorts[port], qBoxCalFactors[j].frequency,
			qBoxCalFactors[j].ports[port].sourceFactor, qBoxCalFactors[j].ports[port].measureFactors[0],
			qBoxCalFactors[j].ports[port].measureFactors[1], qBoxCalFactors[j].ports[port].measureFactors[2],
			qBoxCalFactors[j].ports[port].measureFactors[3]);
			fprintf (fd, " %12.6f %12.6f %12.6f %12.6f %12.6f\n", 
			qBoxCalFactors[j].ports[port].couplerFactors[0],
			qBoxCalFactors[j].ports[port].couplerFactors[1], qBoxCalFactors[j].ports[port].couplerFactors[2],
			qBoxCalFactors[j].ports[port].couplerFactors[3]);
		}
	}	
	
	fclose (fd);
}


void readQBoxErrorTerms(void)
{

	FILE *fd;
	int port, j;
	char fileName[128];

#ifndef WIN32
	char dir[256];
	EnvisionGetCalibrationDir(dir);
	sprintf (fileName, "%s%s",dir, "qBoxErrorTerms");
#else
	char		buffer[512];		
	sprintf (fileName, "%s.sti",tester->GetSysPath("qBoxErrorTerms",buffer));
#endif
	
	fd = fopen (fileName, "w");
	if (fd == NULL)
	{
		printf("File %s cannot be opened for write\n", fileName);
		return;
	}

	
	fprintf (fd, "Q Port  Frequency      e00          e10e01       e11\n");
	
	for (port = 0; port < 3; port++)
	{
		for (j = 0; j < numQBoxFreqs; j++) 
		{	
		//	fprintf (fd, " %s    %12.1lf   %12.6f %12.6f %12.6f %12.6f %12.6f %12.6f \n", 
			fprintf (fd, " %s    %12.1lf      %12.6f %12.6f %12.6f \n", 
			qPorts[port], qBoxErrorTerms[j].frequency, 
			qBoxErrorTerms[j].ports[port].e00.real,
		//	qBoxErrorTerms[j].ports[port].e00.imag,
			qBoxErrorTerms[j].ports[port].e10e01.real,
		//	qBoxErrorTerms[j].ports[port].e10e01.imag,
			qBoxErrorTerms[j].ports[port].e11.real);
		//	qBoxErrorTerms[j].ports[port].e11.imag);
		}
	}	
	
	fclose (fd);


}
