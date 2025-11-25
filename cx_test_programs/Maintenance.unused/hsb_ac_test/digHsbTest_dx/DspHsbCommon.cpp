/*
 * Copyright (c) 2003 StepTech Inc.
 * All Rights Reserved
 */
// ------------------------------------------------------------------------- 
// ADD CHANGE COMMENTS TO AwgHsCommon.h TO UPDATE REVISION DATE AND NUMBER
// ------------------------------------------------------------------------- 


#include "StdAfx.h"
#include "TestExecApi.h"


#include "digHsbTest.h"
#include "DspHsbCommon.h"

extern UINT g_firstAwgHsBoardSlot;
extern UINT g_firstDigHsbBoardSlot; //DigHsb
UINT		g_passFlag;


CCV_STATE	g_calState;
SYS_TYPE	sysType;

// Local Variables
static UINT		g_initialized;



// Constants common to both Calibration and Verify
const char *ID_STR			= "DIGHS Part #: %8s, Serial #: %8s, Rev #: %2s";
const char *OVI_PRES		= "OVI Presence Test";
const char *OVI_CAL			= "OVI Calibration State Test";
const char *WDS_PRES		= "DIGHS Presence Test";
const char *SLOT_STR		= "Board Slot Test";
const char *FILTER_STR		= "<< %s Filter >>";
const char *RANGE_STR		= "  << %s Range >>";
const char *OVI_FORCE_STR	= "         OVI Voltage Forced %s";
const char *DIGHS_MEAS_STR	= "         Waveform Avg. Voltage Measured %s";
const char *OFFSET_STR		= "         Offset Measured %s";
const char *DC_FLAT_STR		= "         Waveform Flatness Test %s";
const char *COMPUTED_OFFSET = "         Zero Amp OVI Offset %s";
const STEPREG ALL_OPEN		= 0xFFFF;
const float	INPUT_RESISTANCE = 50.0f;
const ULONG START_ADDR = 40;
const UINT	DWELL_TIME		= 1;

static  int   g_meterInitialized = 0;
const int METER_BOX = 22;
const char *STATUS_STR[2]	 = {"FAILED","PASSED"};
const char *CAL_STATE_STR[6] = {"FAILED","PASSED","ABORTED","NOT_RUN","INCOMPLETE","NO_CCV"};

const struct poleStrs POLES[VER_POLES] ={{"    << Single Ended Positive >>","+"},
										 {"    << Single Ended Negative >>","-"},
										 {"    << Balanced >>","+/-"}
										};

const char *FILTERS[VER_FILTERS] =		 {	"ByPass",	
											"22MHzLPF",	
											"28MHzLPF",
											"40MHzLPF"};
const char *AWG_FILTERS[VER_FILTERS] =	 {	"ByPass",	
											"50MHzLPF",	
											"70MHzLPF",
											"100MHzLPF"};
//static char DIGHSBRANGE[14][80] = {"NONE","75mV","100mV","150mV","200mV","310mV","400mV","625mV","875mV","1.25V","1.75V",
//                                  "2.5V","3.5V","5V"};

const char *COAX_CONNECTION[VER_COAX] =	  {"COAX_USER",
										   "COAX_SYS",
										   "COAX_CAL" };

const char *DUT_CONNECTION[VER_DUT] =	  {"DUT_SE_P_A",
										   "DUT_SE_N_A",
										   "DUT_DIFF_A",
										   "DUT_SE_P_B",
										   "DUT_SE_N_B",
										   "DUT_DIFF_B"};


const DIGHSB_FILTER FILTER_MAP[VER_FILTERS] = {	DIGHSB_FILTER_BYPASS,
												DIGHSB_FILTER_22MHZ,
												DIGHSB_FILTER_28MHZ,
												DIGHSB_FILTER_40MHZ,
												DIGHSB_FILTER_NONE };
const AWGHSB_FILTER AWG_FILTER_MAP[VER_FILTERS] = {	AWGHSB_FILTER_BYPASS,
													AWGHSB_FILTER_50MHZ,
													AWGHSB_FILTER_70MHZ,
													AWGHSB_FILTER_100MHZ,
													AWGHSB_FILTER_NONE };

const char *EXT_FILTER_CONN[EXT_FILT_INDEX] =  {"1.6MHZ",
												"4MHZ",
												"16MHZ",
												"25MHZ",
												"40MHZ",
												"64MHZ",
												"100MHZ"};
const double DIG_PASS_BAND_FRQ[4] = {200.0e6, 22.0e6, 28.0e6, 40.0e6};
const double AWG_PASS_BAND_FRQ[4] = {110.0e6, 50.0e6, 70.0e6, 100.0e6};

/*const double inFreqArray[15] = {600e3,700e3,1e6,
								2e6,  4e6,  8e6,
								10e6, 15e6, 20e6,
								30e6, 35e6, 37e6,
								50e6, 60e6, 75e6};
*/
const double inFreqArray[10] = {1e6, 3.2e6, 8e6, 12e6, 15e6, 20e6, 24e6, 37e6, 60e6, 75e6};

const double normalizedArray[200] = {0,	-0.0166,	-0.01635,	0.01514,	-0.00146,	-0.06762,	-0.10595,	-0.11792,
-0.10376,	-0.1311,	-0.21191,	-0.21069,	-0.26367,	-0.2976,	-0.31982,	-0.34375,
-0.39209,	-0.39624,	-0.43627,	-0.44751,	-0.46606,	-0.4663,	-0.5083,	-0.49047,
-0.51025,	-0.51538,	-0.51123,	-0.50464,	-0.4707,	-0.4646,	-0.44873,	-0.45581,
-0.38379,	-0.41064,	-0.37866,	-0.37377,	-0.36279,	-0.40283,	-0.40527,	-0.44897,
-0.52368,	-0.50659,	-0.56762,	-0.6521,	-0.69897,	-0.73217,	-0.67163,	-0.69751,
-0.7229,	-0.81128,	-0.86889,	-0.94116,	-1.01147,	-1.07934,	-1.12671,	-1.17749,
-1.2268,	-1.27417,	-1.30688,	-1.36596,	-1.43823,	-1.49096};  // Array to account for fixture loss SE B+





/*
const DIGHSB_RANGE RANGE_MAP[VER_RANGES] = { DIGHSB_RANGE_MAX_V,
											 DIGHSB_RANGE_MID_V,
											 DIGHSB_RANGE_MIN_V
										   };
*/
const DIGHSB_CONN_TYPE DIGHSB_COAX_MAP[VER_POLES] = {DIGHSB_CONN_COAX_USER,
													 DIGHSB_CONN_COAX_SYS,
													 DIGHSB_CONN_COAX_CAL
													};
const AWGHSB_CONN_TYPE AWGHSB_COAX_MAP[VER_POLES] = {AWGHSB_CONN_COAX_USER,
													 AWGHSB_CONN_COAX_SYS,
													 AWGHSB_CONN_COAX_CAL
												    };

const DIGHSB_CONN_TYPE DIGHSB_DUT_MAP[VER_DUT]	  = {   DIGHSB_CONN_DUT_SE_P_A,             // 01  K1               K13
														DIGHSB_CONN_DUT_SE_N_A,             // 02  K3               K15
														DIGHSB_CONN_DUT_DIFF_A,             // 03  K1, K3           K13, K15
														DIGHSB_CONN_DUT_SE_P_B,             // 08  K7               K4
														DIGHSB_CONN_DUT_SE_N_B,             // 10  K9               K6
														DIGHSB_CONN_DUT_DIFF_B,             // 18  K7, K9           K4, K6
													};	
const AWGHSB_CONN_TYPE AWGHSB_DUT_MAP[VER_DUT]	  = {   AWGHSB_CONN_DUT_SE_P_A,             // 01  K1               K13
														AWGHSB_CONN_DUT_SE_N_A,             // 02  K3               K15
														AWGHSB_CONN_DUT_DIFF_A,             // 03  K1, K3           K13, K15
														AWGHSB_CONN_DUT_SE_P_B,             // 08  K7               K4
														AWGHSB_CONN_DUT_SE_N_B,             // 10  K9               K6
														AWGHSB_CONN_DUT_DIFF_B,             // 18  K7, K9           K4, K6
													};

const DIGHSB_RANGE	DIGHSB_RANGE_MAP[VER_RANGES] = {	DIGHSB_RANGE_NONE,  // disconnected
														DIGHSB_RANGE_75MV,      // 0dB atten X16 gain
														DIGHSB_RANGE_100MV,     // 3dB  X16
														DIGHSB_RANGE_150MV,     // 6dB  X16
														DIGHSB_RANGE_200MV,     // 9dB  X16
														DIGHSB_RANGE_310MV,     // 0dB  X4
														DIGHSB_RANGE_400MV,     // 3dB  X4
														DIGHSB_RANGE_625MV,     // 6dB  X4
														DIGHSB_RANGE_875MV,     // 9dB  X4
														DIGHSB_RANGE_1_25V,     // 0dB  X1
														DIGHSB_RANGE_1_75V,     // 3dB  X1
														DIGHSB_RANGE_2_5V,      // 6dB  X1
														DIGHSB_RANGE_3_5V,      // 9dB  X1
														DIGHSB_RANGE_5V,        // 12dB atten X1 Gain
													};

const float AWGHSB_RANGE_MAP[VER_RANGES] = {0.0, 37.5e-3, 50.0e-3, 75.0e-3, 100.0e-3, 155.0e-3, 200.0e-3,
											312.5e-3, 412.5e-3, 625.0e-3, 875.0e-3, 1.25, 1.75, 2.5};

//typical Amplitude(dBm)                   ={-38.5, -16.0, -12.49,-10.0, -6.19, -3.97, -0.102, -37.69, 5.9, 8.8, 11.93, 14.8, 17.95}
const float AmpLoopBackLoLimit[VER_RANGES] ={0.0, -42.0, -19.0, -15.0, -13.0, -9.0, -7.0, -3.0, -1.0,  3.0,  6.0,  9.0, 12.0, 15.0};
const float AmpLoopBackHiLimit[VER_RANGES] ={0.0, -34.0, -11.0, -07.0, -05.0, -1.1,  1.0,  5.0,  7.0, 11.0, 14.0, 17.0, 19.0, 23.0};

const struct XYM POLE_FACTORS[VER_POLES] =  {{1.0,1.0,1.0}, 
											 {1.0,-1.0,-1.0}, 
											 {-1.0,1.0,-1.0}
											};

const STEPREG SBA_BUS_RELAY_MAP[VER_POLES] = {~(0x1|0x8|0x400),
											  ~(0x1|0x8|0x1000), 
											  ~(0x1|0x100|0x1000)
											 };

const unsigned int OVI_CHAN_MAP[VER_POLES] = {	OVI_CHAN1, 
												OVI_CHAN2, 
												OVI_CHAN3
											 };


void ShowRevisionDetails(UINT awgHsSlot, UINT digHsbSlot)
{
	char	outStr[128],
			slot_num_buff[32];
	sprintf(outStr,"DspHsbSystem Checker Revision:  %s.  Built:  %s",REVISION, LAST_COMPILE);
	sprintf (slot_num_buff, "AWGHS/ DIGHSB in SLOTS %d/ %d",awgHsSlot,digHsbSlot );
	tester->DLog(AUTONUM, outStr, slot_num_buff);
	ShowTraceMessage (outStr, MESSAGE_TYPE_INFO);

}
//======================================================================
void ShowTraceMessage (const char *message, TRACE_MESSAGE_TYPE TypeID)
{
	if ((TypeID >= MESSAGE_TYPE_ERROR) &&
		(TypeID <= MESSAGE_TYPE_INFO) &&
		(tester->GetModeVarBool(VERBOSE_MODE)))
	{
		TraceMessage (message, TypeID, "DspHsbSystem Checker Test");
	}
}
//======================================================================
void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID)
{
  if (((TypeID == MESSAGE_TYPE_INFO)    || 
     (TypeID == MESSAGE_TYPE_WARNING) || 
     (TypeID == MESSAGE_TYPE_ERROR)   || 
     (TypeID == MESSAGE_TYPE_DEBUG))  &&  (tester->GetModeVarBool(VERBOSE_MODE))) 
    {
        TraceMessage (message,TypeID,"DIGHSB Checker Test");
    }
}
//========================================================
UINT GetSlotNumber (int boardType)
{
    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    
	if(boardType == DIGHSB)
	{
		tester->GetGParmInt("Slot");//slot = tester->GetModeVarInt("SLOT"); //tester->GetGParmInt("Slot");
		if (slot < 2)
		{
		g_firstBoardSlot = 0;

		for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
		{
			if ( !g_firstBoardSlot )
			if ( dighsb->IsDigHsb(i) )
			{
				g_firstBoardSlot = i;
				break;
			}
		}

		slot = g_firstBoardSlot;
		sprintf (message, "Slot not specified, using first DIGHSB board found in slot %d.", slot);
		TraceMessage(message, MESSAGE_TYPE_INFO);
		}

		if (dighsb->IsDigHsb(slot))
		return slot;

		sprintf (message, "Slot %d is not a DIGHSB board.", slot);
		TraceMessage(message);
	}
	
	else if(boardType == AWGHSB)
	{
		slot = tester->GetGParmInt("Slot");//tester->GetModeVarInt("SLOT"); //
		if (slot < 2)
		{
		g_firstBoardSlot = 0;

		for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
		{
			if ( !g_firstBoardSlot )
			if ( awghsb->IsAwgHsb(i) )
			{
				g_firstBoardSlot = i;
				break;
			}
		}

		slot = g_firstBoardSlot;
		sprintf (message, "Slot not specified, using first AWGHSB board found in slot %d.", slot);
		TraceMessage(message, MESSAGE_TYPE_INFO);
		}

		if (awghsb->IsAwgHsb(slot))
		return slot;

		sprintf (message, "Slot %d is not a AWGHSB board.", slot);
		TraceMessage(message);
	}
	
	else
	{
		sprintf (message, "Enter board Type AWGHSB or DIGHSB in getSlot Function at slot %d.", slot);
		TraceMessage(message);

	}
    return 0;
}

int InitializeMeter (void)
{
	
	if (meterMan->BoxInit(METER_BOX)==STISTATUS_OK) 
		if(meterMan->RearTerminalsConnected34401A(METER_BOX))
			g_meterInitialized =  1;
		else
			g_meterInitialized = -1;
	else
		g_meterInitialized = 0;
    return g_meterInitialized;
}

//=============================================================
bool getSerialAndVersion(int slot, int boardType)
{
	bool passFlag = true;
	
	//char  buff[256];
	char  buffer[128];
	CString str;
	CString BrdStr = "DIGHSB";
	 // initial dlog
	if(boardType == DIGHSB)
	{	
		StiFlashHeader  dighsbHeader;
		BrdStr = "DIGHSB";
		if (dighsb->ReadEEPromHeader(slot, dighsbHeader) != STISTATUS_ERROR)
		{
			//display serial of the board
			sprintf(buffer,"%8s",dighsbHeader.GetSerialNumber());
			str.Format("%s%s", "Board Serial# : ",buffer);
			tester->DLog(AUTONUM, str); 
			//display version of the board
			sprintf(buffer,"Part# :%10s, Board Version# :%2s, Revision # %2s, at SLOT %d  ",dighsbHeader.GetPartNumber(),dighsbHeader.GetBoardVersion(),dighsbHeader.GetBoardRevision(), slot);
			str.Format("%s",buffer);
			tester->DLog(AUTONUM, str); 
		}
	}
	
	else if(boardType == AWGHSB)
	{
		StiFlashHeader  awghsbHeader;
		BrdStr = "AWGHSB";
		if (awghsb->ReadEEPromHeader(slot, awghsbHeader) != STISTATUS_ERROR)
		{
			//display serial of the board
			sprintf(buffer,"%8s",awghsbHeader.GetSerialNumber());
			str.Format("%s%s", "Board Serial# : ",buffer);
			tester->DLog(AUTONUM, str); 
			//display version of the board
			sprintf(buffer,"Part# :%10s, Board Version# :%2s, Revision # %2s, at SLOT %d  ",awghsbHeader.GetPartNumber(),awghsbHeader.GetBoardVersion(),awghsbHeader.GetBoardRevision(), slot);
			str.Format("%s",buffer);
			tester->DLog(AUTONUM, str); 
		}

	}
	else
	{
		tester->SetFailed();
		str.Format("%s Read EEPROM Error",BrdStr);
		ShowTraceMessage (str, MESSAGE_TYPE_ERROR);
		passFlag = false;
	}
	return(passFlag);
}
//==============================================================
//==============================================================

void printBoardInforToFile(int slot, FILE *fileHandle, int boardType)
{	
	//DIGHSB == 1; 
	StiFlashHeader  boardHeader;
	int FPGA = 0; 
	char FpgaName[25]; 
	int  FpgaRev   = 0; 
	
	if(boardType == DIGHSB)
	{
		StiFlashHeader dighsbHeader;
		if (dighsb->ReadEEPromHeader(slot, dighsbHeader) != STISTATUS_ERROR)
		{
			fprintf(fileHandle,"DIGHSB Serial #: %8s, Version #: %2s, Revision # %2s, at SLOT %d\n",dighsbHeader.GetSerialNumber(), 
                dighsbHeader.GetBoardVersion(), dighsbHeader.GetBoardRevision(), slot);
		}

	}
	else if(boardType == AWGHSB)
	{
		StiFlashHeader awghsbHeader;
		if (awghsb->ReadEEPromHeader(slot, awghsbHeader) != STISTATUS_ERROR)
		{
			fprintf(fileHandle,"AWGHSB Serial #: %8s, Version #: %2s, Revision # %2s, at SLOT %d\n",awghsbHeader.GetSerialNumber(), 
                awghsbHeader.GetBoardVersion(), awghsbHeader.GetBoardRevision(), slot);
		}
	}

	else
	{
	    char *buffer = new char [128];
		sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", slot);
		ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
		delete [] buffer;
	}
	//Loop to Read FPGA, CPLD1, CPLD2 Rev   
	for(FPGA = 0; FPGA<=2; FPGA ++)
	{
		dighsb->FPGARev(slot, FPGA, FpgaName, &FpgaRev);
		fprintf(fileHandle,"Firmware name #: %5s, Revision # %4d\n",FpgaName,FpgaRev);
	}
}	
//==============================================================
//Pass in serial number then generate folder base on serial number
//Pass in serial number then generate folder base on serial number
void folderGenerate(char *pathFile, char *buffer, int boardType) 
{
	int flag	 = 0; 
	char s [64];
	char *old	 = new char[64];
 	char *ss	 = new char[256];
	char *oldDir = new char[64];
    
	sprintf( s,"..\\sn%s",buffer);
	if(boardType == DIGHSB)
	{
		//old = ChangeToDir ("c:\\CXTester\\Dlog\\DIGHSB\\start");
		//sprintf( s,"c:\\CXTester\\Dlog\\DIGHSB%s",buffer);
		sprintf( s,"%ssn%s",pathFile,buffer);
		flag =  _mkdir(s);
		if( flag == 0)
		{
			sprintf(ss ,"Directory %s was successfully created\n",s);
			ShowTraceMessage (ss, MESSAGE_TYPE_INFO);
			sprintf( ss,"c:\\CXTester\\Dlog\\DIGHSB%s",buffer);
			//oldDir = ChangeToDir (ss); //change directory to serial number directory
		}
		else
		{
			//sprintf( ss,"c:\\CXTester\\Dlog\\DIGHSB\\sn%s",buffer);
			oldDir = ChangeToDir (s); //change directory to serial number directory
			sprintf(ss, "directory %s aldready exist or PROBLEM creating the folder\n",s );
			ShowTraceMessage (ss, MESSAGE_TYPE_ERROR);
		}
	}
	
	else if(boardType == AWGHSB)
	{
		//old = ChangeToDir ("c:\\CXTester\\Dlog\\DIGHSB\\start");
		//sprintf( s,"c:\\CXTester\\Dlog\\DIGHSB%s",buffer);
		sprintf( s,"%ssn%s",pathFile,buffer);
		flag =  _mkdir(s);
		if( flag == 0)
		{
			sprintf(ss, "Directory %s was successfully created\n",s);
			ShowTraceMessage (ss, MESSAGE_TYPE_INFO);
			sprintf( ss,"c:\\CXTester\\Dlog\\AWGHSB%s",buffer);
			//oldDir = ChangeToDir (ss); //change directory to serial number directory
		}
		else
		{
			//sprintf( ss,"c:\\CXTester\\Dlog\\DIGHSB\\sn%s",buffer);
			oldDir = ChangeToDir (s); //change directory to serial number directory
			sprintf(ss, "directory %s aldready exist or PROBLEM creating the folder\n",s );
			ShowTraceMessage (ss, MESSAGE_TYPE_ERROR);

		}
	}

	else 
	{
		old = ChangeToDir ("c:\\CXTester\\Dlog\\BOTH\\start");
		flag =  _mkdir(s);
		if( flag == 0)
		{
			printf( "Directory %s was successfully created\n",s);
			sprintf( ss,"c:\\CXTester\\Dlog\\BOTH%s",buffer);
			oldDir = ChangeToDir (ss); //change directory to serial number directory
		}
		else
			printf( "directory %s aldready exist or PROBLEM creating the folder\n",s );

	}
	//create dummy file in the folder just generate
	sprintf(pathFile,s);
	FILE *localFileName;
	char *filename = new char[64];
	sprintf(filename,"%s\\dump.txt",s);
	localFileName = fopen(filename, "w");
	delete [] filename;
	fclose(localFileName);
	
	delete [] old;	
    delete [] ss;
	delete [] oldDir;
	//return (s);
}
void CreateSineWave (int nPoints, int nCycles, float amplitude, float phase, double offset, float *waveChan)
{
	float	PI = 4* atan (1.0);
	//float	w; //phase = 0.0; 
	int		i;   
	for (i=0; i<nPoints; i++)
	{
		//arg = 2.0*MLIB_PI*(double(i))/(double(inPoints/numCycles))+phaseRads;
		waveChan [i] = offset + amplitude * (float)(sin(2*PI * (double)i * (((double)nCycles)/((double)nPoints)) + phase));
		//w =  2.0f*PI*(float)(i)*((float)nCycles)/((float)nPoints);
		//waveChan [i] = amplitude * (sin (w-phase * PI/180.0f)); 
		//waveChan [i] = (float)(amplitude * cos(2 * PI * ((float) i) * (nCycles/nPoints) + phase) + offset);
	}
}
//================================================================================
void CosineGenLocal (int inPoints, int numCycles, float ampVpk, float phaseDegs, float *outArray )
{
// This function creates a time domain cosinewave, adding a phase of 90deg creates a sine wave.

	double	phaseRads,arg;

	phaseRads = (phaseDegs/180.0)*MLIB_PI;	
	int		i;
	for (i=0; i<inPoints; i++)
	{
		arg = 2.0*MLIB_PI*(double(i))/((double)inPoints/(double)numCycles)+phaseRads;
		outArray[i] = ampVpk*((float)cos(arg));
	}
}
//==================================================================================
//Feb 2 2005 Tam add for debug Magfft Pwrfft and calculate THD======================
//==================================================================================
void SignalAnalysis(int numPoints, 
					int numCyclesIn, 
					float *inArray, 
					float clkFreq, 
					double chFreq, 
					float &outTHD_dB, 
					float &outSINAD_dB, 
					float &outSNHR_dB,
					float &outsfdr_dB,
					float *pwrSpec,
					bool dataSave,
					char *fileSave)
{
 FILE *outputFile1;
 FILE *outputFile2;
 bool dataFiles = true;
 char timeStamp[200];
 struct tm* t;
 //fileSave  = new char[20];
 time_t curTime;
 curTime=time(0);
 tm t1;
 t=localtime_t(&curTime, &t1);
 sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);
 
 char filename[512];
 if (dataSave)
 {

	//create a file to store spectrum of the tone
	sprintf(filename,"c:\\CXTester\\Dlog\\%s_%s.txt",fileSave,timeStamp);
	outputFile1 = fopen(filename,"w");
	fprintf(outputFile1,"Bin;\t\tFreqBin(kHz);\tPowerSpec(vrms);\tPowerSpec(dB)\n");
 }	
 const int numMEASURE = 5; 
 int   i = 0;

 double harmonicPwr = 0.0;
 double totalPower  = 0.0;
 double freqMag_dB  = 0.0 ;
 double binTone	    = 0.0 ;
 int index = 7;

 // Allocate Data Array Memory
 int *binArray    = new int [index];
 float *harmArray = new float[index];
 float *freqMagTemp   = new float[numPoints/2];
 double *fundMagArray = new double[numMEASURE];
 double *freqBin      = new double[numPoints/2];
 
 bool avgPwr = false;
 Pwrfft (numPoints, avgPwr, inArray ,pwrSpec); //get powerspectrum              
 if (dataSave) //save DC component to file first
 {
	binTone = 0 * clkFreq / (double)(numPoints);
	freqMag_dB = 10*log10((double)pwrSpec[0]);
	fprintf(outputFile1,"%i;\t%17.5f;\t%16.12f;\t%16.12f\n",0,binTone,pwrSpec[0],freqMag_dB);

 }
 
 for(i = 1; i <numPoints/2; i++) 
 {
	totalPower = totalPower + pwrSpec[i]; //calculate total power
	if (dataSave)  //print all bin tone to the file so can use this data to analyze 
	{
		binTone = i * clkFreq / (double)(numPoints);
		freqMag_dB = 10*log10((double)pwrSpec[i]);
		fprintf(outputFile1,"%i;\t%17.5f;\t%16.12f;\t%16.12f\n",i,(binTone/1e3),pwrSpec[i],freqMag_dB);
	}
 }

 fclose(outputFile1);
// totalPower = totalPower + (0.5*pwrSpec[numPoints/2]); //add power of Nyquist bin

 //---Verify AC performance and store data to file
 if(dataSave)
 {
	//create file to save AC characteristic  
	sprintf(filename,"c:\\CXTester\\Dlog\\%s_%s_%s.txt",fileSave,"ACPerformance",timeStamp);
	outputFile2 = fopen(filename,"w");
 }
		
 outSINAD_dB    = SINAD(numPoints, numCyclesIn, pwrSpec);
 outSNHR_dB     = SNHR (numPoints, numCyclesIn, pwrSpec, 1);
 outTHD_dB      = THD  (numPoints, numCyclesIn, index,pwrSpec, binArray, harmArray);
 outsfdr_dB     = SFDR (numPoints, numCyclesIn, index,pwrSpec);

 for(int i = 0; i <= (index-2); i++)          //number of harmonic is 7  
 {
	 int bin = binArray[i];
	 fprintf(outputFile2,"%s%d; %d;\t%12.6f\n","harmonicNumer",(i+2),bin,harmArray[i]);
 }

 if (dataSave)
 {
	fprintf(outputFile2,"\nFrequency(MHz);\tTHD_dB(dB);\tSINAD_dB(dB);\tSNHR_dB(dB);\tSFDR(dB)\n");
	fprintf(outputFile2,"%10.5f;\t%10.3f;\t%10.3f;\t%10.3f;\t%10.3f\n",(chFreq/1e6),outTHD_dB,outSINAD_dB,outSNHR_dB,outsfdr_dB);
 }
  	// clean up
	delete [] binArray;
    delete [] harmArray;
	delete [] pwrSpec;
	delete [] freqBin;
	delete [] freqMagTemp;
    delete [] fundMagArray;
	fclose(outputFile2);
}		

//===Calculate THD(Total harmonic distortion)======
float THD (int numPoints, int toneBin, int nHarmonics, float *powerSpec, int *outBinHarm, float *outHarmArray)
{
  float harmonicPwr = 0.0;
  float local_THD_dB = 0;
  int index = 0;
  int bin   = 0;
  int i     = 0;
  int imageBand = 0;
  int image = 0;
  int tempBin = 0;
  for(index = 2, i = 0; index <= nHarmonics; index++, i++)          //number of harmonic is 7  
  { 
	bin = ((index*toneBin)%numPoints);
	if(bin > numPoints/2)
    {
		bin = numPoints - bin;
		imageBand = (int)(2*bin/numPoints - 0.5);
		image = (int)(bin - imageBand*numPoints/2);
		if ((imageBand%2) == 0)
		{
			bin = image;
		}
		else
		{
			bin = numPoints/2 - image;
		}
	}
	if(bin == numPoints)
	{
		harmonicPwr = harmonicPwr + (0.5*powerSpec[bin]);
	}
	if((bin != 0)&&(bin != toneBin)&&(bin != tempBin) && (bin != (int)(numPoints/2)))
	{
		harmonicPwr = harmonicPwr + powerSpec[bin];
		outHarmArray[i] = (float) 10*log10(powerSpec[bin]/powerSpec[toneBin]);
		tempBin = bin;
	}
	else
	{
		;
	}
	outBinHarm[i] = bin;
  }
  local_THD_dB   = (float) 10*log10(harmonicPwr / powerSpec[toneBin]); 
  return (local_THD_dB);
}
//===Calculate SNRHR or SNR(Ratio of fundamental Signal to combine noise none harmonic)======
float SNHR (int numPoints, int toneBin, float *magSpec, int startBin)//float *powerSpec)
{
    float local_snhr_dB  = 0.0;
	float sumSquare = 0.0, sum = 0.0;
    int bin = 0, tempBin = 0, i = 0;
	//float *arraySNHRTone = new float[numPoints];    
  if(startBin == NULL){startBin = 1;}
  for(bin = startBin, i = 0; bin < numPoints/2; bin++, i++)
	{
		if(bin % toneBin != 0)//do not sum the fundamental and harmonic
		{
			if((((numPoints) - bin)% toneBin) !=0) //do not sum alias harmonic
			{	
				sumSquare += magSpec[bin] * magSpec[bin]; //use for magFFT
				//sum += powerSpec[bin];
				//arraySNHRTone[bin] = powerSpec[bin]; //add for debug
			}
		}
	}
	local_snhr_dB = (float)(20 * log10(magSpec[toneBin]/sqrt(sumSquare)));
	//local_snhr_dB = (float)(10 * log10(powerSpec[toneBin]/sqrt(sum)));
    //delete(arraySNHRTone);
	return (local_snhr_dB);
}
//===Calculate SINAD(Ratio of fundamental Signal to combine of noise and distortion)=========
float SINAD (int points, int toneBin, float *magSpec) //float *powerSpec)
{
    float local_sinad_dB  = 0.0;
	float sum = 0.0;
	float sumSquare  =0.0;

	for(int bin = 1; bin < points/2; bin++)
	{
		if(bin != toneBin) //do not sum the fundamental
			sumSquare += magSpec[bin] * magSpec[bin]; //sum of square off noise and harmonics
			//sum += powerSpec[bin];                  //this power spec aldready in square
	}
	local_sinad_dB = (float)(20 * log10(magSpec[toneBin]/sqrt(sumSquare)));
	//local_sinad_dB = (float)(10 * log10(powerSpec[toneBin]/sqrt(sum)));
    return (local_sinad_dB);
}
//===Calculate SFDR(spurious free dynamic range include hamonic)=======================================
float SFDR (int points, int toneBin, float percent, float *magSpec)//float *powerSpec)
{
    
    int  n = 0, index = 0;
    float local_sfdr_dB = 0.0 , maxPower = 0.0;
  	float max, max2;
	float loPoint = 1.0;
	float hiPoint = points/2;
	float orghiPoint = hiPoint;
	float orgloPoint = loPoint;

  if(percent != 100)
	{
		loPoint = (int)(toneBin *(1 - percent/100));
		if(loPoint <orgloPoint) {loPoint = orgloPoint;}
		hiPoint = (int)(toneBin *(1 + percent/100));
		if(hiPoint >orghiPoint) {hiPoint = orghiPoint;}
	}
  index = toneBin + 1; 	
	max = MaxVal(loPoint, (toneBin - 1), magSpec); //powerSpec);
	max2 = MaxVal((toneBin+1), hiPoint, magSpec) ; //powerSpec);
	if (max2 > max)
	{max = max2;}
	if (max == 0)
	{max = 9999;}
	if (magSpec[toneBin] != 0)
	 {
	  //local_sfdr_dB = (float) (10 * log10(powerSpec[toneBin] / max));
  	  local_sfdr_dB = (float) (20 * log10(magSpec[toneBin] / max));

	 }
	else
	 {maxPower = (6.0/sqrt(2.0))*(6.0/sqrt(2.0));
	  local_sfdr_dB = (float) (20 * log10(maxPower/max));
	 } 
	return (local_sfdr_dB);
}
//===Calculate SNRHR or SNR(Ratio of fundamental Signal to combine noise none harmonic)======
float SNHR_AROUND_TONE (int numPoints, int toneBin, float *magSpec, float percent)//float *powerSpec)
{
  float local_snhr_dB  = 0.0;
	float sumSquare = 0.0, sum = 0.0;
  int bin = 0, tempBin = 0, i = 0;
	//float *arraySNHRTone = new float[numPoints];    
	int loBin = 1;
	int hiBin = (int)numPoints/2;

  if(percent != 100)
	{
		loBin = (int)(toneBin *(1 - percent/100));
		hiBin = (int)(toneBin *(1 + percent/100));
	}
  for(bin = loBin, i = 0; bin < hiBin; bin++, i++)
	{
		if(bin % toneBin != 0)//do not sum the fundamental and harmonic
		{
			if((((numPoints) - bin)% toneBin) !=0) //do not sum alias harmonic
			{	
				sumSquare += magSpec[bin] * magSpec[bin]; //use for magFFT
				//sum += powerSpec[bin];
				//arraySNHRTone[bin] = powerSpec[bin]; //add for debug
			}
		}
	}
	local_snhr_dB = (float)(20 * log10(magSpec[toneBin]/sqrt(sumSquare)));
	//local_snhr_dB = (float)(10 * log10(powerSpec[toneBin]/sqrt(sum)));
    //delete(arraySNHRTone);
	return (local_snhr_dB);
}

//===Intermodulation_dbm(Input dbm Array)====================================================
float ThidrOrderIntercept_dBm(int numPoints, int toneBin1, int toneBin2, float sampFreq, float *powerSpec_dBm)
{
	float out_TOI_dBm = 0.0;
	float fundTone1_dBm   = 0.0;
	float fundTone2_dBm   = 0.0;
	float pwr2T2subT1_dBm = 0.0;
	
	int twoF2subF1  = 0;
	int twoF1subF2  = 0;
	
	fundTone1_dBm = powerSpec_dBm[toneBin1];
	fundTone2_dBm = powerSpec_dBm[toneBin2];

	twoF2subF1		= 2*toneBin2 - toneBin1; 
	pwr2T2subT1_dBm = powerSpec_dBm[twoF2subF1];
		
	out_TOI_dBm = (fundTone2_dBm + (fundTone2_dBm - pwr2T2subT1_dBm)/2);
	return (out_TOI_dBm);
}
//===Intermodulation( Input Vrms array)=========================================
float ThidrOrderIntercept(int numPoints, int toneBin1, int toneBin2, float sampFreq, float *powerSpecVrms)
{
	float out_TOI_dB = 0.0;
	float fundTone1   = 0.0, fundTone1_dB   = 0.0;
	float fundTone2   = 0.0, fundTone2_dB   = 0.0;
	float pwr2T2subT1 = 0.0, pwr2T2subT1_dB = 0.0;
	
	int twoF2subF1  = 0;
	int twoF1subF2  = 0;
	
	fundTone1 = powerSpecVrms[toneBin1];
	fundTone2 = powerSpecVrms[toneBin2];

	fundTone1_dB = 10 * log10(fundTone1);
	fundTone2_dB = 10 * log10(fundTone2);
	
	twoF2subF1     = 2*toneBin2 - toneBin1; 
	pwr2T2subT1    = powerSpecVrms[twoF2subF1];
	pwr2T2subT1_dB = 10 * log10(pwr2T2subT1);
	
	out_TOI_dB = (fundTone2_dB + (fundTone2_dB - pwr2T2subT1_dB)/2);
	return (out_TOI_dB);
}

//===Calculate number of cycles array base on NumberPoints, Fsampling,  Ftone start, Ftone stop and step
//===Calculate number of cycles array base on NumberPoints, Fsampling,  Ftone start, Ftone stop and step
int CalculateInputM (int N, double Fs,
					 double FtStart, double FtStop, 
					 double FtStep,int mArray[], double ftArray[])
{
  double localM  = 0.0;
  double localFt = 0.0;
  int    tempM   = 0.0;
  int i = 0;
  for (i = 0, localFt = FtStart; localFt <= FtStop; localFt = localFt + FtStep)
  { 
	localM = N * localFt / Fs;
	tempM  = (int)(localM + 0.5);
	if(tempM % 2 == 0) 
	{ 
		tempM = tempM + 1;
	}
    mArray [i] = tempM;
    ftArray[i] = mArray[i] * Fs /(double)N; //calculate Ftone base on new M cycles
    i++ ; 
  } 
 return (i - 1);
}

//===Calculate Ftone================================================
double CalculateFtone(int    N,      // (in)  number of samples
					   int    M,	  // (in)  bin number
					   double Fs)     // (in)  sampling frequency
{
    double Ftone; // (out) tone frequency
    Ftone = ((double) M) * Fs / ((double) N); // in kHz
 return Ftone;
}

//===Calculate Bin===================================================
int CalculateBin(int    N, 	    // (in)    number of samples
				 double  Fs,	// (in)    sampling frequency (in kHz)
				 double *Ftone) // (inout) desired tone frequency (in kHz)
{
    double Mtemp     = 0.0;
	double M_local   = 0.0;
    int    M		 = 0;  	// (out)   bin number
	int    NyqRegion = 1;   //  0< Region1 <F2/2 ,  Fs/2<Region2<1Fs;
							// Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs;
						    //2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
							//3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs;
    M_local =  (*Ftone *(double)(N))/Fs;	     // calculate fractional M: 
    M  =  (int)(M_local + 0.5);				     // round to get an integer value for M:
    Mtemp = M;

	*Ftone = ((double) (M)) * Fs / ((double) N); // calculate actual bin tone 
 	while(Mtemp > (N/2))
    {
    	Mtemp = N - Mtemp;
		NyqRegion = NyqRegion + 1;
    	if(Mtemp<0){Mtemp = (Mtemp * (-1));	}
    }			
    M = (int)Mtemp;
 return M;
}

//===Calculate Fs===================================================
void CalculateFs(int   N, 		// (in)    number of samples
				 int  *M,  		// (out)   bin number
				 double *Fs,	// (inout) desire sampling frequency (in kHz)
				 double  Ftone) // (in)    input tone frequency (in kHz)
{
    double M_local  = 0.0;
    double Fs_local = 0.0;
   
    M_local = (double)N * (Ftone) / (*Fs);			 // calculate fractional M
    *M  =  (int)(M_local + 0.5);					 // round to get an integer value for M
    Fs_local = (double)N * Ftone / ((double) (*M));  // calculate actual tone frequency // in kHz  
	if (Fs_local >105e6)
	{
     *Fs = 105e6;
      M_local = (double)N * (Ftone) / (*Fs); // calculate fractional M:
     *M  =  (int)(M_local + 0.5);			 // round to get an integer value for M:
	}
	else
	{ 
	 *Fs = Fs_local;
	}
}

//===Open file with time stamp function =====================
FILE *openSaveFile(char *fileSave)
{ 
	FILE *localFileName;
	char timeStamp[200];
	char filename[512];
	struct tm* t;
 	time_t curTime;
	curTime=time(0);
        tm t1;
	t=localtime_t(&curTime, &t1);
	
	sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);
	//sprintf(filename,"c:\\CXTester\\Dlog\\%s_%s.txt",fileSave,timeStamp);
	sprintf(filename,"..\\%s_%s.txt",fileSave,timeStamp);
	localFileName = fopen(filename, "w");

	return(localFileName); 
}
//======================================================
FILE *openSaveFile(char *fileSave, char *path)
{ 
	FILE *localFileName;
	char timeStamp[200];
	char filename[512];
	struct tm* t;
 	time_t curTime;
	curTime=time(0);
        tm t1;
	t=localtime_t(&curTime, &t1);

	sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);
	//sprintf(filename,"c:\\CXTester\\Dlog\\%s_%s.txt",fileSave,timeStamp);
	if(path != NULL)
	{
		//ChangeToDir (path); //change directory to serial number directory
		sprintf(filename,"%s\\%s_%s.txt",path,fileSave,timeStamp);
	}
	else
		sprintf(filename,"c:\\CXTester\\Dlog\\%s_%s.txt",fileSave,timeStamp);
		//sprintf(filename,"..\\%s_%s.txt",fileSave,timeStamp);
	
	localFileName = fopen(filename, "w");
	fprintf(localFileName,"%s\n\n",timeStamp);  //print time Stamp to file
	return(localFileName); 
}
//===Program two signal generator with two tone======================
void TwoToneSource(int gpibGen1, int gpibGen2, float level1, double freq1, float level2, double freq2)
{
	SmeSetOutput (gpibGen1, freq1, level1);
	SmeSetOutput (gpibGen2, freq2, level2);
	SmeGateOn  (gpibGen1);
	SmeGateOn  (gpibGen2);
}
//================================================================
float FindRipple(int startBin, int PBBin, float *inArray, float *outArray)
{
	//int PBBin = 0; //temp for debug
	float ripple = 0.0;
	ArrayExtrema (startBin, PBBin, inArray ,outArray); //find max, min data point with its frequency
	ripple = fabs(outArray[0] - outArray[2]);  //peak to peak ripple test in pass band
	return ripple;
}
//================================================================
float Find_dBPoint(int k, float PointdB, float *inArray, float *freqArray, float *dBPointArray,float *peakArray)
{
    float dBPointFreq = 0;
    float *tempArray = new float[k];
	ArrayScalarAddition (k, inArray, PointdB ,dBPointArray); //add 3dB to each array element to find 3dB point
	ArrayAbsLocal ((k), dBPointArray ,tempArray);  //make abs value to all array element to find 3dB point
	ArrayExtrema ((k), tempArray ,peakArray); //find max and min after add 3dB to its array element
	dBPointFreq = freqArray[(int)peakArray[3]]; //3dB point relative to firt freq point
	float tempDiff = abs(peakArray[0] - peakArray[2]);
	if (tempDiff < PointdB && dBPointFreq < 110e6){dBPointFreq = 200 ;} //set hi freq if could not find dB point in pass band
	delete[] tempArray;
	return dBPointFreq;
}
//================================================================
float Find_dBPointGeneric(int k, float PointdB, float *inArray, float *freqArray, float *peakArray, float *absdBArray)
{
    float *dBPointArray = new float[k];
	float dBPointFreq = 0;
    ArrayScalarAddition (k, inArray, PointdB ,dBPointArray); //add 3dB to each array element to find 3dB point
	ArrayAbsLocal ((k), dBPointArray ,absdBArray);  //make abs value to all array element to find 3dB point
	ArrayExtrema ((k), absdBArray ,peakArray); //find max and min after add 3dB to its array element
	dBPointFreq = freqArray[(int)peakArray[3]]; //3dB point relative to firt freq point
	//float tempDiff = abs(peakArray[0] - peakArray[2]);
	//if (tempDiff < PointdB && dBPointFreq < 110e6){dBPointFreq = 200e6 ;} //set hi freq if could not find dB point in pass band
	delete[] dBPointArray; 
	return dBPointFreq;
}
//==================================================================
float freq_dBPoint(int k, float dBPoint, float *indBArray, float *inFreqArray, float *outMinResult, int *outCount) 
{	
	float *peakArray3   = new float[4];
	float *tempAbsArray = new float[k];
	float *temp40dBFreq = new float[k];
	float fourtydBFreq  =  Find_dBPointGeneric((k), dBPoint, indBArray, inFreqArray , peakArray3, tempAbsArray);//cal 3dB point
	float *minResult	= new float[k - peakArray3[3]]; 
	float tempMin       = 99;
	outMinResult[0]     = peakArray3[2];
	int pIndex = 0;
	int qIndex = 0; 
	for(pIndex = (peakArray3[3])+1; pIndex <k; pIndex++)
	{
		tempMin =  tempAbsArray[pIndex];	
		if(outMinResult[0] == tempMin)
		{
			qIndex++;
			outMinResult[qIndex] = tempMin;
		}
	}
	delete []temp40dBFreq;
	delete []tempAbsArray;
	delete []peakArray3;
	outCount[0] = qIndex; 
	return fourtydBFreq;
}
//===============================================================
void ArrayAbsLocal(int inPoints, float *inArray ,float *outArray)
{
// This function returns an array whose elements are the base 10 logarithm
// of the input element.
	int		i;
	float	*tempArray1;

	tempArray1 = new float[inPoints];
	ArrayCopy(inPoints,inArray,tempArray1);

	for (i=0; i<inPoints; i++)
	{
		outArray[i] = (float)fabs((double)tempArray1[i]);
	}
	delete [] tempArray1;
}


void AC(int numPoints, int numCyclesIn, float *inArray, 
		float clkFreq, double chFreq, 	float &outTHD_dB, 
		float &outSINAD_dB, float &outSNHR_dB, float &outSFDR_dB, float *pwrSpec,
		bool dataSave,	char *fileN)
{
// FILE *outputFile1;
 char timeStamp[200];
 struct tm* t;
// char filename[512];
 
 time_t curTime;
 curTime=time(0);
 tm t1;
 t=localtime_t(&curTime, &t1);
 sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

  if (dataSave)
 {	
	 saveSpectrumFile(numPoints, inArray, clkFreq, chFreq, 	fileN);
 }	
 
 int index = 7;
 // Allocate Data Array Memory
 int *binArray    = new int [index];
 float *harmArray = new float[index];
  
 bool avgPwr  = false;
 bool rmsBool = false;

 Pwrfft (numPoints, avgPwr, inArray ,pwrSpec); //get powerspectrum    
 //Magfft (numPoints, rmsBool, inArray ,pwrSpec); //get Magfft array     
 outTHD_dB      = THD  (numPoints, numCyclesIn, index,pwrSpec, binArray, harmArray);  		
 
 Magfft (numPoints, rmsBool, inArray ,pwrSpec); //get Magfft array     
 outSINAD_dB    = SINAD(numPoints, numCyclesIn, pwrSpec);
 outSNHR_dB     = SNHR (numPoints, numCyclesIn, pwrSpec, 1);
 outSFDR_dB     = SFDR (numPoints, numCyclesIn, 10.0,pwrSpec);
 
 // clean up
 delete [] binArray;
 delete [] harmArray;
	
}
 //===SAVE SPECTRUM FUNCTION====================================================
 void saveSpectrumFile(int numPoints, float *inArray, float clkFreq, double chFreq, 	char *fileN)
 {
	FILE *outputFile1;
	char timeStamp[200];
	struct tm* t;
	char filename[512];
	 
	time_t curTime;
	curTime=time(0);
        tm t1;
	t=localtime_t(&curTime, &t1);
	sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

	int k = 0;
	float *MagTemp	= new float[numPoints/2];
	LogdBm(numPoints,50, inArray ,MagTemp);    //calculate dBm of an array waveForm  
	float *freqArray = new float[(int)(numPoints/2)];
	int m = 0;
	for(m = 0 ; m<(int)(numPoints/2); m++)
	{
		freqArray[m] = m*(clkFreq/numPoints);
	}
	//create a file to store spectrum of the tone
		//sprintf(filename,"c:\\CXTester\\Dlog\\%s_%s_%6.3f.txt",fileSave,timeStamp,(chFreq/1e6));
	sprintf(filename,"%s\\_%s_%6.3f.txt",fileN,timeStamp,(chFreq/1e6));
	outputFile1 = fopen(filename,"w");
	fprintf(outputFile1,"Spectrum of %10.6 MHz\n",chFreq);
	fprintf(outputFile1,"Fs = %7.4f, Ft = %7.4f, N = %d\n",clkFreq,chFreq,numPoints);
	fprintf(outputFile1,"Bin\tPowerSpec(dBm)\n");

	for(k = 0; k<numPoints/2; k++)
	{		
		fprintf(outputFile1,"%i\t%7.3f\n",k,MagTemp[k]);
	}
	delete[] MagTemp;
	delete[] freqArray;
	fclose(outputFile1);
 }
//-----generate folder, file and save board infor to file-------------------
FILE *openFolderFileSave(int slot, char *fileInfor, int boardType)
{
	
	char  serBuff[10];
	char  *pathBuff = new char[256];

	if(boardType == AWGHSB)
	{	StiFlashHeader  awghsbHeader;
		if (awghsb->ReadEEPromHeader(slot, awghsbHeader) != STISTATUS_ERROR)
		{
			sprintf(serBuff,"%9s", awghsbHeader.GetSerialNumber());
			sprintf(pathBuff,"%s","c:\\CXTester\\Dlog\\AWGHSB\\");
			folderGenerate(pathBuff, serBuff, AWGHSB); 
		}
		else
		{ 
			char *buffer = new char [128];
			sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", slot);
			ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
			delete [] buffer;
		}
	}
	else if(boardType == DIGHSB)
	{	StiFlashHeader  dighsbHeader;
		if (dighsb->ReadEEPromHeader(slot, dighsbHeader) != STISTATUS_ERROR)
		{
			sprintf(serBuff,"%9s", dighsbHeader.GetSerialNumber());
			sprintf(pathBuff,"%s","c:\\CXTester\\Dlog\\DIGHSB\\");
			folderGenerate(pathBuff, serBuff, DIGHSB); 
		}
		else
		{ 
			char *buffer = new char [128];
			sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", slot);
			ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
			delete [] buffer;
		}	
	}
	else 
	{
		;

	}
	FILE *outputFileName = openSaveFile(fileInfor,pathBuff);
	delete [] pathBuff;	
	return outputFileName;
}

//============================================================================================================
BOOL AwgSourceWaveArrayToDig (int awgSlot, int awgChan, AWGHSB_CONN_TYPE awgConnect, double awgRange, AWGHSB_FILTER  awgFilter,
							  unsigned int awgN, double awgFs, double *toneArray, int *mArray, 
							  int digSlot, int digChan, DIGHSB_CONN_TYPE digConnect,DIGHSB_RANGE digRange,DIGHSB_FILTER digFilter,
							  unsigned int digN, double digFs, double *outLevelArray, 
                              float *thddB, float *sinaddB, float *snhrdB, float *sfdrdB, int sizeWaveArray, char *folderFileName)
{
	bool    dataSave  = (tester->GetParmBool("DATA_SAVE")   != FALSE);
	BOOL    boardCal  = tester->GetParmBool("BOARD_CAL");
	BOOL    digTest   = tester->GetParmBool("DIG_TEST"); //if dig under test, digTest == true
	BOOL    gnuPlotEn = FALSE;
	        gnuPlotEn = tester->GetParmBool("GNU_PLOT_EN");
	
	char timeStamp[200];
	struct tm* t;
	char plotFilename[550];
	const unsigned int sz = 4;
	bool gridOn = true;
	char Title[200], thdLb[48], sinadLb[48], snhrLb[48], sfdrLb[48], levelLabel[48], FsNLabel[100];
	const char *Xlable,*Ylable, *X2label, *Y2label; 

	 
	time_t curTime;
	curTime=time(0);
        tm t1;
	t=localtime_t(&curTime, &t1);
	sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);
		
	char tempChar1[300];
	char tempChar2[300];
	char tempChar3[600];
	sprintf(tempChar1,"%s_%s%s",folderFileName,AwgHsbCon[awgConnect],timeStamp);

		//create a file to store spectrum of the tone
	int flag =  _mkdir(tempChar1);
	_getcwd(tempChar2, 400);
	sprintf(tempChar3,"%s\\%s",tempChar2,tempChar1);
	//	_chdir(currentDirInfor);
	//	flag =  _mkdir(timeStamp);
		
	float Vpeak = 1.0;
	CString str;
	int size = sizeWaveArray; //sizeof(mArray)/sizeof(mArray[0]);     
	unsigned int startAddr = 0x0000;	
	BOOL testFailed	= FALSE;
  	StiFlashHeader  awghsbHeader;
	char boardVer[5];
	int awgBVer = 0;
	if (awghsb->ReadEEPromHeader(awgSlot, awghsbHeader) != STISTATUS_ERROR)
	{
		sprintf(boardVer,"%2s",awghsbHeader.GetBoardVersion());
		awgBVer = atoi(boardVer);
	}
	if(awgBVer >= 2)
	{
		int SINX_EN = 0x8;//8 tor turn on, 0 to turn off
		//AwgHsbDacRegWrite(awgSlot,awgChan, SINX_EN, AWGHSB_DAC_CTRL2);
	}
 
	if (digN > ARRAY_SIZE)	// Number of samples too large!!!
	{	
		return testFailed;
	}
	// Select sampling clock and set up Awg connect path
	if(awgRange <0.3125 && ((awgConnect == AWGHSB_CONN_DUT_DIFF_A) || (awgConnect == AWGHSB_CONN_DUT_DIFF_B)))
	{
		Vpeak    = awgRange/0.3125;
		awgRange = 0.3125;
	}
	if(awgRange <0.15625 && ((awgConnect != AWGHSB_CONN_DUT_DIFF_A) || (awgConnect == AWGHSB_CONN_DUT_DIFF_B)))
	{
		Vpeak    = awgRange/0.15625;
		awgRange = 0.15625;
	}
	
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
	//if(awgBVer == 2 &&  awgConnect <= AWGHSB_CONN_COAX_CAL && awgConnect >=AWGHSB_CONN_COAX_SYS) 
	//{
	//	float offSetVolts = -0.125;
	//	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_DAC,offSetVolts);
	//	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
	//}
	
	tester->WaitmSec(10);

	//Setup connection of Dig to capture 
	dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, digFs);
 	
	//use external awg or dig
	bool ext     = false;  //this is add to debug dig with external clock
	bool awg_clk = false;
	ext      = (tester->GetParmBool("EXT_CLK") != FALSE);
	awg_clk  = (tester->GetParmBool("AWG_CLK") != FALSE);
	if(ext == true)
	{
		if(awg_clk == true) //use awg clk for dig (awgJ10 to digJ9)
		{
			awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, digFs);
			dighsb->SelectClock(digSlot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
		}
		else				 //use dig clk for awg (awgJ9 to digJ10)
		{
			dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, digFs);
			awghsb->SelectClock(awgSlot,AWGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
		}
	}
	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_DAC,0.0);
	dighsb->Connect(digSlot,digChan,digConnect,digRange,digFilter);
	tester->WaitmSec(70);		    
//--Setup to control the external filter---------------
	unsigned int oviSlot = 2;
	unsigned int oviChan = 8;
	CoaxControlInit();
	CoaxControlDefault (oviSlot);
	CoaxConnect(oviSlot, oviChan);    
	tester->WaitmSec(50);
//--Setup UTP ------------------------------------------		
	int utpAvgCount  = 512;
	bool sixteenBits = false;
	
	int utpCount = 1;
	digN = (int)(utpCount* digN);
	if(digN > MEM_8M)
	{
		tester->SetFailed();
		str.Format("OverFlow");
		ShowTraceMessage (str, MESSAGE_TYPE_ERROR);
		return (0);
	}
	int utpSize     = (int)(digN/utpCount);
	float *utpArray = new float[utpSize+1];
	int haftUtpSize = (int)(utpSize/2);
	int k = 0;	 
	float *freqArrayMHz = new float[size];
	float *flLevelArr   = new float[size];

	for(k = 0; k<size; k++)
	{
		float  *waveform  = new float[awgN];
		CosineGenLocal (awgN, mArray[k], Vpeak, -90.0, waveform);
		awghsb->LoadWaveform(awgSlot, awgChan, startAddr, awgN , 0, waveform);//overide function will load 
		
		tester->WaitmSec(50);
		double awgTOut = 50.0e-3; //50ms
		awgTOut = ((double)awgN/awgFs) * 2.0;
		bool awgcheckTimeout = false;
		awgcheckTimeout = (awghsb->Wait(awgSlot,awgChan, awgTOut) != STISTATUS_OK);
		if(awgcheckTimeout == true)
		{
			str.Format("%s%d%s", "awgChan", awgChan, "capture time out");
			tester->DLog(AUTONUM, str);
		}
		if((awgConnect >= AWGHSB_CONN_COAX_SYS) && (awgConnect <=AWGHSB_CONN_COAX_CAL))//avoid norminal cal factor create offset on coax path
		{
			awghsb->Disconnect(awgSlot, awgChan);
			awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
		}

		float Ftone = ((float)(mArray[k]) * awgFs/(float)(awgN));// in Hz
		
		//Setup external relay for dig test-------------
		if(digTest && (digConnect == DIGHSB_CONN_DUT_SE_N_B))
		{
			if(Ftone <1e6 && oviChan != 1){oviChan = 1;	CoaxConnect(oviSlot, oviChan); }						//close 1.6MHz external filter
			else if(Ftone >=1e6		&& Ftone <6e6  && oviChan !=2){oviChan = 2;	CoaxConnect(oviSlot, oviChan);}	//close 6.4MHz external filter
			else if(Ftone >=6e6		&& Ftone <9e6  && oviChan !=3){oviChan = 3; CoaxConnect(oviSlot, oviChan);}	//close 10MHz external filter
			else if(Ftone >=9.0e6	&& Ftone <16e6 && oviChan !=4){oviChan = 4; CoaxConnect(oviSlot, oviChan);}	//close 16MHz external filter
			else if(Ftone >=16e6	&& Ftone <25e6 && oviChan !=5){oviChan = 5; CoaxConnect(oviSlot, oviChan);}	//close 25MHz external filter
			else if(Ftone >=25e6	&& Ftone <40e6 && oviChan !=6){oviChan = 6; CoaxConnect(oviSlot, oviChan);}	//close 40MHz external filter
			else if(Ftone >=40e6	&& Ftone <64e6 && oviChan !=7){oviChan = 7; CoaxConnect(oviSlot, oviChan);}	//close 64Mz external filter
			else if(Ftone >=64e6                   && oviChan !=8){oviChan = 8;	CoaxConnect(oviSlot, oviChan);}	//close 100MHz external filter
			else ;
		}
		//Connect DIG filter base on input frequency----------------------------------
		bool enDigFilter = true;
		if(enDigFilter == true)
		{
			if(Ftone <= 20.0e6)
			{
				dighsb->Connect(digSlot,digChan,digConnect,digRange,DIGHSB_FILTER_22MHZ);
			}
			else if(Ftone > 20.0e6 && Ftone <= 28.00e6)
			{
				dighsb->Connect(digSlot,digChan,digConnect,digRange,DIGHSB_FILTER_28MHZ);
			}
			else if(Ftone <= 40.00e6)
			{
				dighsb->Connect(digSlot,digChan,digConnect,digRange,DIGHSB_FILTER_40MHZ);
			}
			else 
				dighsb->Connect(digSlot,digChan,digConnect,digRange,DIGHSB_FILTER_BYPASS);
		}

		enDigFilter = (tester->GetParmBool("EN_DIG_FILTER") != FALSE); //if dig filter bypass
		if(enDigFilter == false)
		{
			dighsb->Connect(digSlot,digChan,digConnect,digRange,DIGHSB_FILTER_BYPASS);
		}
		
		//Start AWG--------------------------------------------------
		awghsb->Start(awgSlot, awgChan, startAddr, awgN, 0, AWGHSB_TRIGGER_CPU, 0);
		delete [] waveform;
		tester->WaitmSec(500);
		
		// Start ADC samples (immediate PC trigger mode):
		dighsb->DefineWaveform(digSlot,digChan, "Wave",startAddr,digN, 1, sixteenBits);
		dighsb->Start(digSlot,digChan, "Wave", false, false, utpAvgCount);
		float tOut = ((float)digN/digFs) * 10.0 * utpAvgCount;
		bool checkTimeout = (dighsb->Wait(digSlot,digChan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("%s%d%s", "digChan", digChan," capture time out");
			tester->DLog(AUTONUM, str);
			exit(0);
		}
		bool DigOverange = (dighsb->GetOverRangeFlag(digSlot, digChan) != FALSE);
		if(DigOverange == true)
		{
			str.Format("%s%d%s", "digChan", digChan," over range");
			tester->DLog(AUTONUM, str);
			exit(0);
		}

		// Read out samples from memory using driver
		if(digChan == 2)
		{
			dighsb->ReadWaveform(digSlot,digChan, "Wave", NULL, fArray,  digN, startAddr);
		}
		else
			dighsb->ReadWaveform(digSlot,digChan, "Wave", fArray, NULL,  digN, startAddr);

		//Calculate toneBin------------------------------
		int toneBin  = mArray[k];
		if(toneBin > haftUtpSize)
		{
			double inputFreq = Ftone;
			toneBin = CalculateBin(utpSize, digFs, &inputFreq);
		}

		//Calculate frequency axis base on bin res and fouries frequency
		float *freqArray = new float[(int)(digN/2)];
		int m = 0;
		for(m = 0 ; m<(int)(digN/2); m++)
		{
			freqArray[m] = m*(digFs/digN);
		}
		//AC variable-------------------------------------
		float outTHD_dB   = 0.0;
		float outSINAD_dB = 0.0; 
		float outSNHR_dB  = 0.0; 
		float outSFDR_dB  = 0.0;

		bool  dataSave	= false; //set true if want to save spectrum file
		float *MagTemp  = new float[haftUtpSize];    
		//Calculate AC character of the capture-------
		//Do UTP average-----------------------------
		if(utpCount >1) //if utp greater than1 do utp average
		{
			UTPAverage(utpCount, digN, fArray, utpArray); 
			LogdBm(utpSize,50, utpArray ,MagTemp);
			float *pwrSpec = new float[haftUtpSize];
			AC(utpSize, toneBin, utpArray, digFs, Ftone, outTHD_dB, outSINAD_dB, 
			outSNHR_dB, outSFDR_dB, pwrSpec, dataSave, tempChar3);
			delete [] pwrSpec;
		}
		else 
		{
			LogdBm(utpSize,50, fArray ,MagTemp);
			float *pwrSpec = new float[haftUtpSize];
			AC(utpSize, toneBin, fArray, digFs, Ftone, outTHD_dB, outSINAD_dB, 
			outSNHR_dB, outSFDR_dB, pwrSpec, dataSave, tempChar3);
			delete [] pwrSpec;
		}
		outLevelArray[k] = MagTemp[toneBin];  //find amplitude of Main tone
		flLevelArr[k]    = (float)(outLevelArray[k]);
		
		if(gnuPlotEn)
		{
		 //Plot data to file use GNUplot-------------------
		 sprintf(plotFilename,"%s\\%s%d_%s_%6.3f.gif",tempChar3,"ch",awgChan,"tone",(Ftone/1e6));
		
		 sprintf(Title, "LOOPBACK AWGRange = %f, DIGRange = %s, DIG_CONN= %s, AWG_CONN= %s,tone %6.3f MHz",
			            awgRange, DIGHSBRANGE[digRange],DigHsbCon[digConnect],AwgHsbCon[awgConnect],(Ftone/1e6)) ;
	
		 Xlable = "Frequency";
		 Ylable = "Level (dBm)";
		 sprintf(FsNLabel,"CH%d, AwgFs= %6.3fMHz, AwgN= %d, DigFs= %6.3fMHz, DigN= %d",awgChan,(awgFs/1e6), awgN, (digFs/1e6), utpSize) ;
		 X2label = FsNLabel;	              
		 Y2label = "";
		 float xPos  = freqArray[m-100];
		 float yPos  = -10.0 ;
		 sprintf(levelLabel,"LEVEL = %5.3fdBm @(%6.3f,%9.3f)",outLevelArray[k], xPos, yPos-12);  	
		 sprintf(thdLb,  "THD   = %5.3fdB @(%6.3f,%9.3f)",outTHD_dB, xPos, yPos)  ;
		 sprintf(sinadLb,"SINAD = %5.3fdB @(%6.3f,%9.3f)",outSINAD_dB, xPos, yPos-3.0); 
		 sprintf(snhrLb, "SNHR  = %5.3fdB @(%6.3f,%9.3f)",outSNHR_dB, xPos, yPos-6.0) ;
		 sprintf(sfdrLb, "SFDR  = %5.3fdBc @(%6.3f,%9.3f)",outSFDR_dB, xPos, yPos-9.0);  
		 SetGNUplotGraphLabels(Title, Xlable, X2label, Ylable, Y2label, gridOn, thdLb, sinadLb, snhrLb, sfdrLb, levelLabel);
		 GNUplot(freqArray,  MagTemp, (unsigned int)(utpSize/2), plotFilename,false);//"C:/Temp/DutPlot.gif", true );	// create "C:/Temp/out.gif", don't open it
	       }
		//Limit variable for print out dlog-------------------------------------------
		float ampLoLimit	= 5.0;		float ampUpLimit	= 10.0;
		float thdLoLimit	= -160.0;	float thdUpLimit	= -50.0;
		float sinadLoLimit  = 50.0;		float sinadUpLimit  = 160.0;
		float snhrLoLimit	= 60.0;		float snhrUpLimit	= 160.0;
		float sfdrLolimit	= 70.0;		float sfdrUpLimit	= 160.0;
		
		STEPREG readData = 0x0;
		awghsb->ReadRegister(awgSlot,AWGHSB_DAC_CTRL2, &readData);
		if(awgBVer >= 2 && readData == 0x8)
		{
			ampLoLimit	= 1.0;		
			ampUpLimit	=  7.0;
		}
		if(Ftone>8.0e6 && Ftone <=12.5e6)
		{
			thdUpLimit	= -47.0;  //due to high THD on old art work of 974-1005-01
			sinadLoLimit= 47.0;		
		}
		if(Ftone > 26.0e6 )
		{
			sfdrLolimit	= 67.0;
		}

		if(boardCal)
		{
			ampLoLimit	= -3.0;		ampUpLimit	= 3.0;
		}
		if((digConnect <= DIGHSB_CONN_DUT_DIFF_B) || (awgConnect <= AWGHSB_CONN_DUT_DIFF_B))
		{
			ampLoLimit = AmpLoopBackLoLimit[digRange]; ampUpLimit = AmpLoopBackHiLimit[digRange];
			thdLoLimit	= -160.0;	thdUpLimit	= -50.0;
			sinadLoLimit= 50.0;	    sinadUpLimit= 160.0;
			snhrLoLimit	= 50.0;		snhrUpLimit	= 160.0;
			sfdrLolimit	= 70.0;		sfdrUpLimit	= 160.0;
		}
		if(Ftone > 40e6)
		{
			thdUpLimit	 = -40.0;
			sinadLoLimit = 40.0;	
			snhrLoLimit	 = 40.0;	
			sfdrLolimit	 = 60.0;	
		}

		str.Format("%s%d%s%d%s%10.6f%s", "digChan", digChan, " awgChan", awgChan, " Amplitue at", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outLevelArray[k], ampLoLimit, ampUpLimit, U_dBm);
		str.Format("%s%d%s%d%s%10.6f%s", "digChan", digChan, " awgChan", awgChan, " THD   at   ", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outTHD_dB, thdLoLimit, thdUpLimit, U_dB);
		str.Format("%s%d%s%d%s%10.6f%s", "digChan", digChan, " awgChan", awgChan, " SINAD at   ", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outSINAD_dB, sinadLoLimit, sinadUpLimit, U_dB);
		str.Format("%s%d%s%d%s%10.6f%s", "digChan", digChan, " awgChan", awgChan, " SNHR  at   ", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrUpLimit, U_dB);
		str.Format("%s%d%s%d%s%10.6f%s", "digChan", digChan, " awgChan", awgChan, " SFDR  at   ", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLolimit, sfdrUpLimit, U_dBc);

		thddB[k]    = outTHD_dB;
		sinaddB[k]  = outSINAD_dB;
		snhrdB[k]   = outSNHR_dB;
		sfdrdB[k]   = outSFDR_dB;
		freqArrayMHz[k] = (float)(toneArray[k]/1e6);
		if(outSNHR_dB <snhrLoLimit || outSINAD_dB <sinadLoLimit || outSFDR_dB <sfdrLolimit || outTHD_dB > thdUpLimit)
		{
			tester->WaitmSec(1);
		}
		tester->WaitmSec(10);
		dighsb->Stop(digSlot, digChan);
		awghsb->Stop(awgSlot, awgChan);
		delete [] MagTemp;
		delete [] freqArray;
	}
	dighsb->Disconnect(digSlot, digChan);
	awghsb->Disconnect(awgSlot, awgChan);
	CoaxClear (oviSlot);
	
	if(gnuPlotEn)
	{
	 //PLOT AC variable vs frequency-------------------------------------
	
	 Xlable = "Freq(MHz)";
	 //plot Thd
	 Ylable = "THD(dBc)";
	 sprintf(plotFilename,"%s\\%s%d_%s.gif",tempChar3,"ch",awgChan,"THDvsFREQ");
	 sprintf(Title, "LOOPBACK, THD vs FREQ, AWGRange= %f, DIGRange= %s, DIG_CONN= %s, AWG_CONN= %s",
					awgRange, DIGHSBRANGE[digRange],DigHsbCon[digConnect],AwgHsbCon[awgConnect]) ;
	 SetGNUplotGraphLabels(Title, Xlable, X2label, Ylable, Y2label, gridOn);
	 GNUplot(freqArrayMHz, thddB, size, plotFilename,false);//"C:/Temp/DutPlot.gif", true );	// create "C:/Temp/out.gif", don't open it
	 //plot Sfdr-----------------
	 Ylable = "SFDR(dBc)";
	 sprintf(plotFilename,"%s\\%s%d_%s.gif",tempChar3,"ch",awgChan,"SFDRvsFREQ");
	 sprintf(Title, "LOOPBACK, SFDR vs FREQ, AWGRange= %f, DIGRange= %s, DIG_CONN= %s, AWG_CONN= %s",
					awgRange, DIGHSBRANGE[digRange],DigHsbCon[digConnect],AwgHsbCon[awgConnect]) ;
	 SetGNUplotGraphLabels(Title, Xlable, X2label, Ylable, Y2label, gridOn);
	 GNUplot(freqArrayMHz, sfdrdB, size, plotFilename,true);//"C:/Temp/DutPlot.gif", true );	// create "C:/Temp/out.gif", don't open it
	 //plot Snhr-----------------
	 Ylable = "SNHR(dB)";
	 sprintf(plotFilename,"%s\\%s%d_%s.gif",tempChar3,"ch",awgChan,"SNHRvsFREQ");
	 sprintf(Title, "LOOPBACK, SNHR vs FREQ, AWGRange= %f, DIGRange= %s, DIG_CONN= %s, AWG_CONN= %s",
					awgRange, DIGHSBRANGE[digRange],DigHsbCon[digConnect],AwgHsbCon[awgConnect]) ;
	 SetGNUplotGraphLabels(Title, Xlable, X2label, Ylable, Y2label, gridOn);
	 GNUplot(freqArrayMHz, snhrdB, size, plotFilename,true);
	 //plot Sinad-----------------
	 Ylable = "SINAD(dB)";
	 sprintf(plotFilename,"%s\\%s%d_%s.gif",tempChar3,"ch",awgChan,"SINADvsFREQ");
	 sprintf(Title, "LOOPBACK, SINAD vs FREQ, AWGRange= %f, DIGRange= %s, DIG_CONN= %s, AWG_CONN= %s",
					awgRange, DIGHSBRANGE[digRange],DigHsbCon[digConnect],AwgHsbCon[awgConnect]) ;
	 SetGNUplotGraphLabels(Title, Xlable, X2label, Ylable, Y2label, gridOn);
	 GNUplot(freqArrayMHz, sinaddB, size, plotFilename,true);
	 //plot Amplitude-------------
	 Ylable = "Amplitude(dBm)";
	 sprintf(plotFilename,"%s\\%s%d_%s.gif",tempChar3,"ch",awgChan,"AplitudevsFREQ");
	 sprintf(Title, "LOOPBACK, AMPLITUDE vs FREQ, AWGRange= %f, DIGRange= %s, DIG_CONN= %s, AWG_CONN= %s,",
					awgRange, DIGHSBRANGE[digRange],DigHsbCon[digConnect],AwgHsbCon[awgConnect]) ;
	 SetGNUplotGraphLabels(Title, Xlable, X2label, Ylable, Y2label, gridOn);
	 GNUplot(freqArrayMHz, flLevelArr, size, plotFilename,true);
       }

  delete [] utpArray;
  delete [] freqArrayMHz;
  delete [] flLevelArr;
  return testFailed;
}
//===FUNCTION FOR COAXIAL RELAY USE OVI TO CONTROL=============================
void CoaxControlInit()
{
  unsigned int oviSlot = 2;
  unsigned int oviChan = 1;
  ovi->BoardInit(oviSlot);

  CoaxControlDefault (oviSlot);
}
//===SetDefault=================================================
void CoaxControlDefault (unsigned int oviSlot)
{
  unsigned int oviChan = 1;
  double oviCurrentClampVal = 1.0; //1A range
  double oviSetVoltage = 0.0;
  double tempCurrentClamp = 0.001; //1ma
  //===Set ovi to open J2-J8 at default=========================
  
  for(oviChan = 8; oviChan >1 ; oviChan --)
  {
    oviSetVoltage = 0; //set ovi to 12 to balance with 12 volt from coax switch
    ovi->SetVoltage(oviSlot, oviChan, oviSetVoltage, tempCurrentClamp, -tempCurrentClamp, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_BAND_DEFAULT);
    ovi->SetRelays(oviSlot, oviChan, VI_RELAY_CLOSE,VI_RELAY_FORCE);
    ovi->GateOn(oviSlot, oviChan);
  }
  //===sequence to set J1 close without hot switch==============
  oviChan = 1;
  oviSetVoltage = 0;
  ovi->SetVoltage(oviSlot, oviChan, oviSetVoltage, tempCurrentClamp, -tempCurrentClamp, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_BAND_DEFAULT);
  ovi->SetRelays(oviSlot, oviChan, VI_RELAY_CLOSE,VI_RELAY_FORCE);
  ovi->GateOn(oviSlot, oviChan);
  oviSetVoltage = 0.0;//close J1
  ovi->SetVoltage(oviSlot, oviChan, oviSetVoltage, oviCurrentClampVal, -oviCurrentClampVal, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_BAND_DEFAULT);
}
//===Disconnect clear, set OVI back to Zero==============================================
void CoaxClear (unsigned int oviSlot)
{  
  unsigned int oviChan = 1;
  double oviCurrentClampVal = 1.0; //1A range
  double oviSetVoltage = 0.0;
  
  for(oviChan = 8; oviChan >0 ; oviChan --)
  {
    oviSetVoltage = 0; //set ovi to 12 to balance with 12 volt from coax switch
    ovi->SetVoltage(oviSlot, oviChan, oviSetVoltage, oviCurrentClampVal, -oviCurrentClampVal, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_BAND_DEFAULT);
    ovi->SetRelays(oviSlot, oviChan, VI_RELAY_OPEN,VI_RELAY_FORCE);
    ovi->GateOff(oviSlot, oviChan);
    ovi->Disconnect(oviSlot,oviChan);
    oviSetVoltage = 0.0; //set back to zero
    ovi->SetVoltage(oviSlot, oviChan, oviSetVoltage, oviCurrentClampVal, -oviCurrentClampVal, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_BAND_DEFAULT);
  }
}
//===Connect J===============================================================
void CoaxConnect(unsigned int oviSlot, unsigned int oviChan)
{
  CoaxControlDefault (oviSlot); //Set switch to default J1 close
  double oviCurrentClampVal = 1.0; //1A range
  double oviSetVoltage = 0.0;
  double tempCurrentClamp = 0.001; //1ma
  if( oviChan != 1)
  {
    int tempChan = 1;  //set ovi chan to 12 to open relay without spark
    oviSetVoltage = 0; //set ovi to 12 to balance with 12 volt from coax switch
    ovi->SetVoltage(oviSlot, tempChan, oviSetVoltage, tempCurrentClamp, -tempCurrentClamp, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_BAND_DEFAULT);
    ovi->SetRelays(oviSlot, tempChan, VI_RELAY_OPEN,VI_RELAY_FORCE);
    //===set J connection for switch relay===================================
    oviSetVoltage = 0;
    ovi->SetVoltage(oviSlot, oviChan, oviSetVoltage, tempCurrentClamp, -tempCurrentClamp, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_BAND_DEFAULT);
    ovi->SetRelays(oviSlot, oviChan, VI_RELAY_CLOSE,VI_RELAY_FORCE);
    oviSetVoltage = 0.0;
    ovi->SetVoltage(oviSlot, oviChan, oviSetVoltage, oviCurrentClampVal, -oviCurrentClampVal, VI_RANGE_AUTO, VI_RANGE_AUTO, VI_BAND_DEFAULT);
  }
}
//================================================================================
//===END COAXIAL CONTROL==========================================================
//================================================================================

//===BEST FIT AND LINEAR FUNCTION=================================================
void Calculate_best_fit_linearization (float Xval[],	//input array
									   float Yval[],	//input array
									   float *slope,	//output
									   float *intercept,//output 
									   int numPoints)	//input 2^n

//-- linearity : yval = slope * Xval + intercept
{
	
	float  sum_Xval		 = 0.0;
	float  sum_Xval_Xval = 0.0;

	float  sum_Yval		 = 0.0;
	float  sum_Xval_Yval = 0.0;

	int sample			 ;
	int max_sample = numPoints;

    const ZERO_FIX = 1.000e-32;  //--  PREVENT DIVISION BY ZERO

    for (sample = 0; sample < max_sample ; sample++)
	{
        sum_Xval = sum_Xval + Xval[sample] ;

        sum_Xval_Xval = sum_Xval_Xval + Xval[sample]*Xval[sample];

        sum_Yval = sum_Yval + Yval[sample];

        sum_Xval_Yval = sum_Xval_Yval + Xval[sample]*Yval[sample];
    }
								
    *slope = (float)((max_sample)*sum_Xval_Yval - sum_Xval*sum_Yval) / (float)((max_sample)*sum_Xval_Xval - sum_Xval*sum_Xval + ZERO_FIX);
    *intercept = (sum_Xval_Xval*sum_Yval - sum_Xval*sum_Xval_Yval) / (float)((max_sample)*sum_Xval_Xval - sum_Xval*sum_Xval + ZERO_FIX);
}

//================================================================================
void Best_fit_slope_offset_f(float *best_fit_slope_offset,  //output [0] = slope(m), [1] = offset(b)
							 float *samples,				//input
							 int N)						    //input
{
	float AVal = 0.0;
	float BVal = 0.0; 
	float CVal = 0.0; 
	float DVal = 0.0;
	float EVal = 0.0; 
	float FVal = 0.0;
	float eVal = 0.0;
    int   i    = 0.0;
    float s1, off1, fN ;

    fN = (float)N  ;

    s1   = (samples[N-1] - samples[0]) / (fN - 1.0) ;
    
	off1 = samples[0];

	AVal = (float)(((N * (N + 1) * (2 * N + 1) )) / 6.0) ;
    BVal = (float)( N * (N + 1) ) / 2.0 ;
    CVal = 0.0 ;
    FVal = 0.0 ;

    for (i = 0; i < N; i++ )
    {
        eVal = samples[i] - off1 - ( (float)(i+1) - 1.0 ) * s1 ;
        CVal = CVal + eVal * (float)(i+1) ;
        FVal = FVal + eVal ;
    }

    DVal = (float)( N * (N + 1) ) / 2.0 ;
    EVal = (float)( N ) ;

    best_fit_slope_offset[0] = (CVal * EVal - BVal * FVal) / (EVal * AVal - BVal * DVal) ;
    best_fit_slope_offset[1] = (FVal * AVal - CVal * DVal) / (EVal * AVal - BVal * DVal) ;

    best_fit_slope_offset[0] = best_fit_slope_offset[0] + s1 ;
    best_fit_slope_offset[1] = best_fit_slope_offset[1] + off1 - s1 ;
}

//=======================================================================================
void Best_fit_slope_offset_d(double *best_fit_slope_offset, 
							 double *samples, 
							 int N)
{

    double AVal = 0.0;
	double B;
	double C;
	double D;
	double E;
	double F;
	double e;
    int    i ;
    double s1, off1, fN ;

    fN = (double)N  ;

    s1   = (samples[N-1] - samples[0]) / (fN - 1.0) ;
    off1 = samples[0] ;

    AVal = (double)((N * (N + 1) * (2 * N + 1)) / 6.0);
    B = (double)(( N * (N + 1) ) / 2.0) ;
    C = 0.0 ;
    F = 0.0 ;

    for (i = 0; i < N; i++ )
    {
        e = samples[i] - off1 - ( (double)(i+1) - 1.0 ) * s1 ;
        C = C + e * (double)(i+1) ;
        F = F + e ;
    }

    D = (double)( N * (N + 1) ) / 2.0 ;
    E = (double)( N ) ;

    best_fit_slope_offset[0] = (C * E - B * F) / (E * AVal - B * D) ;
    best_fit_slope_offset[1] = (F * AVal - C * D) / (E * AVal - B * D) ;

    best_fit_slope_offset[0] = best_fit_slope_offset[0] + s1 ;
    best_fit_slope_offset[1] = best_fit_slope_offset[1] + off1 - s1 ;
}

//=================================================================================
//    VOID calculate_bestfit_slope_offset (array, slope, offset, points)
// 
//             DOUBLE  array[];   - Input array. Note that this array is changed by this function.
//             DOUBLE *slope  ;   - Where to put the calculated slope value
//             DOUBLE *offset ;   - Where to put the calculated offset value
//
//    This private function calculated the slope and offset values of the line best fitting
//    to the data set in <array>.  The algorithm used has been modified in comparison to
//    the standard linear regression algorithm in order to make it less susceptible to
//    math round-up errors.
 
void Calculate_best_fit_slope_offset (double *array, //input array
									  double *slope, //output slope
									  double *offset,//output offset 
									  int points)	 //input 2^n
{
    double len;
    double init_slope, init_offset;
    double AVal, BVal, sum, sum_factor;
    int n;
	int pointsCountZero = points - 1;
	
    init_slope = (array [pointsCountZero] - array[0]) / (double) (pointsCountZero);
    init_offset = array[0];

    for (n = 0 ; n < points ; n++)
    {
        array[n] -= ((double) n * init_slope + init_offset);
		printf("array[%d] has value %f\n",n, array[n]);  //add for debug
    }
    len = (double) points;

    AVal	 = (len * ( len + 1.0 ) * ( 2.0 * len + 1.0 )) / 6.0;
    BVal	 = (len * ( len + 1.0 )) / 2.0;
		printf("AVal has value %f\n",AVal);	//add for debug
		printf("BVal has value %f\n",BVal); //add for debug

    for (n = 0, sum = 0.0, sum_factor = 0.0; n < points ; n++)
    {
        sum += array[n];
        sum_factor += (array[n] * (double)(n + 1));
    }

    *slope  = ( len * sum_factor - BVal * sum ) / (AVal * len - BVal * BVal ) + init_slope;
    *offset  = ( AVal * sum - BVal * sum_factor) / (AVal * len - BVal * BVal ) + init_offset - init_slope;
}

//=================================================================================
//  VOID Best_fit_line_f (float *outResult, float *inData, int points)      
//  Performs a best fit linear regression using least square best fit approximation.
//

void Best_fit_line_f ( float *outResult,	//output array 
					   float *inData,		//input array 
					   int points)			//intput 2^n
{
    double *temp;
    int n;
    double slope, offset;
    temp = (double*) malloc(points * sizeof(double)); 

//This array is used by the routine which calculates the
// slope and offset and is changed in the process.
 
    for (n = 0 ; n < points; n++ ) 
        temp[n] = (double) inData[n];

// Call routine to calculate the slope and offset.
 
    Calculate_best_fit_slope_offset (temp, &slope, &offset, points);

//Build the result and return.

    for (n = 0 ; n < points ; n++)
        outResult[n] = slope * (float)(n+1) + offset;

}
//============================================================================
void Best_fit_line_d (double *outResult,	//output array
					  double *inData,		//input array	
					  int points)			//input 2^n
{
    double *temp;
    int n;
    double slope, offset; 
    temp = (double*) malloc(points * sizeof(double)); 

// This array is used by the routine which calculates the
//  slope and offset and is changed in the process.
 
    for (n = 0 ; n < points; n++ ) 
        temp[n] = (double) inData[n];

// Call routine to calculate the slope and offset.

    Calculate_best_fit_slope_offset (temp, &slope, &offset, points);

// Build the result and return.


    for (n = 0 ; n < points ; n++)
        outResult[n] = slope * (double)(n+1) + offset;

} 
//=======================================================================================
/*-h- adc_best_fit_analysis_d()
 * 		[ DOUBLE   result 	]   : output array container to store result
 *      [ DOUBLE   vp   	]   : input argument vp of this DSP function
 *      [ DOUBLE   vm   	]   : input vm of this DSP function
 * 	    [ int	   n      	]   : input n of this DSP function
 *      [ long	   isample  ]   : input sample array for characterization (ADC digital code)
         
          adc_best_fit_analysis(<sampleset>, sampleSize, VP, VN, N, <results>)

         This routine calculates the Gain, Offset, Differential Non-Linearity 
         (DNL) and Integral Non-Linearity (INL) of the ADC based on the 
         best-fit calibration of the converter.  The results are 
         stored in <resuslts> as follows:

                results[1] = Worst Case Maximum DNL Error in LSB's
                results[2] = Float/Double of index of results[1]
                results[3] = Worst case Minimum DNL Error in LSB's
                results[4] = Float/Double of index of results[3]
                results[5] = Worst Case Maximum INL Error in LSB's
                results[6] = Float/Double of index of results[5]
                results[7] = Worst Case Minimum INL Error in LSB's
                results[8] = Float/Double of index of results[7]
                results[9] = Slope ( Volts / LSB )
                results[10]= Vo (Volts at the upper edge of the first code)
                results[11]= Vn (Volts at lower adge of the last code)
                results[12]= Best Fit Line Offset in Volts
         
          The results are assumed to be contained in an integer array
          <sampleset>.  The data is assumed to be generated from a ramp
          input.  The INL and DNL calculations do not require any further
          information.  The number <N> refers to the number of possible
          converter outputs.  A 10 bit ADC would set <N> to 1024.  <VP>
          is the positive peak of the ramp in volts, <VM> is the negative 
          peak of the ramp in volts.  The data type of <VM>, <VP> and <result>
          could be float or double but they all must be the same. */
//================================================================================


void ADC_best_fit_analysis_d(unsigned long *isamples, int sampleSize,
							 double vp, 
							 double vm, 
							 int points, 
							 double *outResult )
{
    // local
    int     	i = 0;
	int			n = 0 ;
	int			tmp_tally_index = 0; 
    int      	sample_size		= 0;
    double      tmp_tally_index_d = 0.0;
    double     *tally, *Hc, *Tc, *Tci ;
    double     *inl ;
    double     	Sval, a, C, AVal, best_fit_parameters[2], *dnl;
    double     	m, b;
	  char 		P_LOG[500];

    //body 
    sample_size = sampleSize;
	n =points;
    // Prerequisite
    tally = (double *)malloc(sizeof( double)*n ) ;
    if (tally == NULL) 
	{
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		return ;
	}

    Hc = (double *)malloc(sizeof( double)*n ) ;
    if (Hc == NULL) 
	{
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		return ;
	}

    Tc = (double *)malloc(sizeof( double)*n ) ;
    if (Tc == NULL) 
	{ 
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
	   	return ; 
	}

    Tci = (double *)malloc(sizeof( double)*n ) ;
    if (Tci == NULL) 
	{ 
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		return ; 
	}

    inl = (double *)malloc(sizeof( double)*n ) ;
    if (inl == NULL) 
	{ 
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		return ; 
	}

    dnl = (double *)malloc(sizeof( double)*n ) ;
    if (dnl == NULL) 
	{ 
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		return ; 
	}

    // body 
    for (i = 0; i < n; i++ )
        tally[i] = 0.0 ;

    for (i = 0; i < sample_size; i++ )
    {
        //tmp_tally_index_d = floor (isamples[i] + 0.5) ;
        tmp_tally_index   = isamples[i] + 1;
        if(tmp_tally_index > n)
        {
            sprintf (P_LOG,"MATH_HISTOGRAM_ERROR");
            return;
        }
        tally[tmp_tally_index -1] = 1.0 + tally[tmp_tally_index-1] ;
    }

    Hc[0] = tally[0] ;
    Tc[1] = 0.5 ;
    for (i = 1; i < n; i++)
        Hc[i] = Hc[i-1] + tally[i] ;

    Tc[n-1] = (double)(n - 2) + 0.5 ;
    
    Sval = Hc[n-1] ;
    a = (Sval - tally[n-1] - tally[0] ) ;
    C = Tc[1] - (Tc[n-1] - Tc[1]) * Hc[0] / a ;
    AVal = (Tc[n-1] - Tc[1]) / a ;
    for (i = 2; i < n-1; i++)
        Tc[i] = C + AVal * Hc[i-1] ;

    
    Best_fit_slope_offset_d( best_fit_parameters,       &Tc[1], n-1  ) ;
    m = best_fit_parameters[0] ; // volts / count 
    b = best_fit_parameters[1] ; // volts 

	//after find slope and offset begin find INL and DNL from here
    for (i = 1; i < n; i++ )
        Tci[i] = m * (double)(i) + b ;

   //  inl[2:n] = (Tc[2:n] - Tci[2:n]) 
    for (i = 1; i < n; i++ )
        inl[i] = (Tc[i] - Tci[i]) ;

    // dnl[2:n-1] = ((Tc[3:n] - Tc[2:n-1]) - m) * m 
    dnl[0] = dnl[n-1] = 0.0;
    for (i = 1; i < n-1; i++ )
        dnl[i] = (Tc[i+1] - Tc[i] - m) * m ;

    Find_ADC_worst_inl_error_d( outResult, dnl, n ) ;
	
    Find_ADC_worst_inl_error_d( &outResult[4], &inl[1], n-1 ) ;

    outResult[5] += 1.0;
    outResult[7] += 1.0;

    outResult[9]  = vm + (vp - vm) / Sval * Hc[0] ;
    outResult[10] = vm + (vp - vm) / Sval * Hc[ n-2 ] ;

    outResult[10] = vm + (vp - vm) / Sval * Hc[ n-2 ] ;

    outResult[8]  = (outResult[10] - outResult[9]) / (double)( n - 2 ) * m ;

    outResult[11] = b * outResult[8] ;

    // Post processing 
    free( tally ) ;
    free( Hc ) ;
    free( Tc ) ;
    free( Tci ) ;
    free( inl ) ;
    free( dnl ) ;
    
}
//===ADC_best_fit_analysis_float=================================================================
void ADC_best_fit_analysis_f(unsigned long *isamples, int sampleSize,	//input interger array
							 float vp,					//max positive of the ramp 
							 float vm,					//max negative of the ramp
							 int points,				//size of an array
							 float *outResult )			//output result array
{
    // local 
    int     		i = 0;
	unsigned int    n = 0 ;
    unsigned int	tmp_tally_index = 0;
    int      		sample_size = 0;
    float			tmp_tally_index_f = 0.0;
    float			*tally, *Hc, *Tc, *Tci ;
    float			*inl ;
    float     		Sval = 0.0;
	float			a	 = 0.0;
	float			C	 = 0.0;
	float			AVal = 0.0;
	float			best_fit_parameters[2], *dnl;
    float     		m = 0.0;
	float			b = 0.0;
	char 			P_LOG[500];

    // body 
    sample_size = sampleSize;
	n =points;
    // Prerequisite 
    tally = (float *)malloc(sizeof( float)*n ) ;
    if (tally == NULL) 
	{
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		printf("%s", P_LOG );
		exit(1) ; //return ;
	}

    Hc = (float *)malloc(sizeof( float)*n ) ;
    if (Hc == NULL) 
	{
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		printf("%s", P_LOG );  
		exit(1) ; //return ;
	}

    Tc = (float *)malloc(sizeof( float)*n ) ;
    if (Tc == NULL) 
	{ 
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
	   	printf("%s", P_LOG );  
	   	exit(1) ; //return ;
	}

    Tci = (float *)malloc(sizeof( float)*n ) ;
    if (Tci == NULL) 
	{ 
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		printf("%s", P_LOG );  
		exit(1) ; //return ; 
	}

    inl = (float *)malloc(sizeof( float)*n ) ;
    if (inl == NULL) 
	{ 
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		printf("%s", P_LOG );  
		exit(1) ; //return ;
	}

    dnl = (float *)malloc(sizeof( float)*n ) ;
    if (dnl == NULL) 
	{ 
		sprintf (P_LOG,"ERROR in adc_best_fit_analysis_d: Out of memory\n");
		printf("%s", P_LOG );  
		exit(1) ; //return ;
	}

    // body 
    for (i = 0; i < (int)n; i++ )
        tally[i] = 0.0 ;

    for (i = 0; i < sample_size; i++ )
    {
        //tmp_tally_index_f = floor (isamples[i] + 0.5) ;
        //tmp_tally_index = (int)tmp_tally_index_f ;
        tmp_tally_index   = isamples[i] + 1; 
        if(tmp_tally_index > n)
        {
            sprintf (P_LOG,"MATH_HISTOGRAM_ERROR");
            printf("%s", P_LOG );  
            exit(1);
        }
        tally[tmp_tally_index -1] = 1.0 + tally[tmp_tally_index-1] ;
    }

    Hc[0] = tally[0] ;
    Tc[1] = 0.5 ;
    for (i = 1; i < (int)n; i++)
        Hc[i] = Hc[i-1] + tally[i] ;

    Tc[n-1] = (float)(n - 2) + 0.5 ;
    
    Sval = Hc[n-1] ;
    a = (Sval - tally[n-1] - tally[0] ) ;
    C = Tc[1] - (Tc[n-1] - Tc[1]) * Hc[0] / a ;
    AVal = (Tc[n-1] - Tc[1]) / a ;
    for (i = 2; i < (int)n-1; i++)
        Tc[i] = C + AVal * Hc[i-1] ;

    
    Best_fit_slope_offset_f( best_fit_parameters,       &Tc[1], n-1  ) ;
    m = best_fit_parameters[0] ; // volts / count 
    b = best_fit_parameters[1] ; // volts 

	//after find slope and offset begin find INL and DNL from here
    for (i = 1; i <(int)n; i++ )
        Tci[i] = m * (float)(i) + b ;

    // inl[2:n] = (Tc[2:n] - Tci[2:n]) 
    for (i = 1; i <(int)n; i++ )
        inl[i] = (Tc[i] - Tci[i]) ;

    // dnl[2:n-1] = ((Tc[3:n] - Tc[2:n-1]) - m) * m 
    dnl[0] = dnl[n-1] = 0.0;
    for (i = 1; i <(int)(n-1); i++ )
        dnl[i] = (Tc[i+1] - Tc[i] - m) * m ;

    Find_ADC_worst_inl_error_f( outResult, dnl, n ) ;
	//
    Find_ADC_worst_inl_error_f( &outResult[4], &inl[1], n-1 ) ;

    outResult[5] += 1.0;
    outResult[7] += 1.0;

    outResult[9]  = vm + (vp - vm) / Sval * Hc[0] ;
    outResult[10] = vm + (vp - vm) / Sval * Hc[ n-2 ] ;

    outResult[10] = vm + (vp - vm) / Sval * Hc[ n-2 ] ;

    outResult[8]  = (outResult[10] - outResult[9]) / (float)( n - 2 ) * m ;

    outResult[11] = b * outResult[8] ;

    // Post processing /
    free( tally ) ;
    free( Hc ) ;
    free( Tc ) ;
    free( Tci ) ;
    free( inl ) ;
    free( dnl ) ;
    
} 
//===============================================================================
//    VOID Find_ADC_worst_inl_error_f(FLOAT *inl_results, FLOAT *inl, int sample_size)
//
//    FLOAT        *inl_results        output CONTAINER for calculated data. Passed by Caller
//    FLOAT        *inl                input data to be executed      
//    INT	        sample_size        input data to be executed      
//=============================================================================== 

void Find_ADC_worst_inl_error_f(float *inl_results, 
								float *inl, 
								int sample_size ) 
{

    int    i ;

    // initialization 
    inl_results[0] = inl[0];
    inl_results[1] = 1.0 ;
    inl_results[2] = inl[0];
    inl_results[3] = 1.0 ;

    // Processing 
    for ( i = 0; i < sample_size; i++ )
    {
        if ( inl[i] > inl_results[0] )
        {
            inl_results[0] = inl[i]  ;
            inl_results[1] = (float)(i+1)  ;
        }

        if ( inl[i] < inl_results[2] )
        {
            inl_results[2] = inl[i]  ;
            inl_results[3] = (float)(i+1)  ;
        }
    }
}

//===============================================================================
//    VOID Find_ADC_worst_inl_error_d(DOUBLE *inl_results, DOUBLE *inl, int sample_size)
//
//    DOUBLE        *inl_results       output CONTAINER for calculated data.Passed by Caller
//    DOUBLE        *inl               input data to be executed      
//    INT           sample_size        input data to be executed      
//================================================================================
void Find_ADC_worst_inl_error_d(double *inl_results, 
								double *inl,          
								int sample_size ) 
{
    int    i ;
    // initialization 
    inl_results[0] = inl[0] ;
    inl_results[1] = 1.0 ;
    inl_results[2] = inl[0] ;
    inl_results[3] = 1.0 ;

    // Processing /
    for ( i = 0; i < sample_size; i++ )
    {
        if ( inl[i] > inl_results[0] )
        {
            inl_results[0] = inl[i]  ;
            inl_results[1] = (double)(i+1)  ;
        }

        if ( inl[i] < inl_results[2] )
        {
            inl_results[2] = inl[i]  ;
            inl_results[3] = (double)(i+1)  ;
        }
    }
}
//=======================================================================================
/*-h- ADC_best_fit_characterization_f()
 * 		[ FLOAT   result 	]   : output array container to store result
 *      [ FLOAT		vp   	]   : input argument vp of this DSP function
 *      [ FLOAT		vm   	]   : input vm of this DSP function
 * 	    [ int	   n      	]   : input n of this DSP function
 *      [ Ulong	   isample  ]   : input sample array for characterization (ADC digital code)
         
       ADC_best_fit_characterization_f(<sampleset>, sampleSize, <VP>, <VM>, N, <results>, ind, dnl)

         This routine calculates the Gain, Offset, Differential Non-Linearity 
         (DNL) and Integral Non-Linearity (INL) of the ADC based on the 
         best-fit calibration of the converter.  The results are 
         stored in <resuslts> as follows:

                results[1] = Worst Case Maximum DNL Error in LSB's
                results[2] = Float/Double of index of results[1]
                results[3] = Worst case Minimum DNL Error in LSB's
                results[4] = Float/Double of index of results[3]
                results[5] = Worst Case Maximum INL Error in LSB's
                results[6] = Float/Double of index of results[5]
                results[7] = Worst Case Minimum INL Error in LSB's
                results[8] = Float/Double of index of results[7]
                results[9] = Slope ( Volts / LSB )
                results[10]= Vo (Volts at the upper edge of the first code)
                results[11]= Vn (Volts at lower adge of the last code)
                results[12]= Best Fit Line Offset in Volts
         
          The results are assumed to be contained in an integer array
          <sampleset>.  The data is assumed to be generated from a ramp
          input.  The INL and DNL calculations do not require any further
          information.  The number <N> refers to the number of possible
          converter outputs.  A 10 bit ADC would set <N> to 1024.  <VP>
          is the positive peak of the ramp in volts, <VM> is the negative 
          peak of the ramp in volts.  The data type of <VM>, <VP> and <result>
          could be float or double but they all must be the same. */
//================================================================================

void ADC_best_fit_characterization_f(unsigned long *isamples, 
									 int sampleSize, float vp, float vm, 
									 int N, float *results, float *inl, float *dnl)
{
     // local
    int   i = 0;
	int tmp_tally_index = 0;
	int n = 0 ;
    long  sample_size = 0;
    float *tally, *Hc, *Tc, *Tci ;
    float Sval = 0.0; 
	float a = 0.0;
	float C = 0.0;
	float Aval = 0.0; 
	float best_fit_parameters[2];
    float m = 0.0, b = 0.0 ;
	char P_LOG[500];
    
    // body 
    sample_size = sampleSize;
	n = N;
 
    // Prerequisite 
    tally =(float *)malloc(sizeof( float)*n ) ;
    if (tally == NULL) 
	{
		sprintf (P_LOG,"ERROR in adc_best_fit_characterization_f: Out of memory\n");
		printf("%s", P_LOG );
		exit(1) ; //return ;
	}

    Hc =(float *)malloc(sizeof( float)*n ) ;
    if (Hc == NULL) 
	{
		sprintf (P_LOG,"ERROR in adc_best_fit_characterization_f: Out of memory\n");
		printf("%s", P_LOG );
		exit(1) ; //return ;
	}

    Tc =(float *)malloc(sizeof( float)*n ) ;
    if (Tc == NULL) 
	{
		sprintf (P_LOG,"ERROR in adc_best_fit_characterization_f: Out of memory\n");
		printf("%s", P_LOG );
		exit(1) ; //return ;
	}

    Tci =(float *)malloc(sizeof( float)*n ) ;
    if (Tci == NULL) 
	{
		sprintf (P_LOG,"ERROR in adc_best_fit_characterization_f: Out of memory\n");
		printf("%s", P_LOG );
		exit(1) ; //return ;
	}

    for (i = 0; i < n; i++ )
        tally[i] = 0.0 ;
	//do tally , histogram of data------------------
    for (i = 0; i < sample_size; i++ )
    {
        tmp_tally_index = isamples[i] + 1 ;
        if(tmp_tally_index > n)
        {
            sprintf (P_LOG,"MATH_HISTOGRAM_ERROR");
            printf("%s", P_LOG );  
            exit(1);
        }
        tally[tmp_tally_index -1] = 1.0 + tally[tmp_tally_index-1] ;
    }
	//------------------------------------------------
    Hc[0] = tally[0] ;
    Tc[1] = 0.5 ; //define first point of a line
    for (i = 1; i < (int)n; i++)
        Hc[i] = Hc[i-1] + tally[i] ; //accumalate sum

    Tc[n-1] = (float)(n - 2) + 0.5 ; //define last point of line
    
    Sval = Hc[n-1] ; //define next value before last tally
    a = (Sval - tally[n-1] - tally[0] ) ; 
    C = Tc[1] - (Tc[n-1] - Tc[1]) * Hc[0] / a ;
    Aval = (Tc[n-1] - Tc[1]) / a ;
    for (i = 2; i <n-1; i++)
        Tc[i] = C + Aval * Hc[i-1] ;

    
    Best_fit_slope_offset_f(best_fit_parameters, &Tc[1], n-1) ;
    m = best_fit_parameters[0] ; // volts / count 
    b = best_fit_parameters[1] ; // volts 

    for (i = 1; i <(int)n; i++ )
        Tci[i] = m * (float)(i) + b ; //create best fit line

    /// inl[2:n] = (Tc[2:n] - Tci[2:n]) 
    inl[0] = inl[n-1] = 0.0;
    for (i = 1; i <(int)n; i++ )
        inl[i] = (Tc[i] - Tci[i]);

    Find_ADC_worst_inl_error_f( &results[4], inl, n ) ;

    // dnl[2:n-1] = ((Tc[3:n] - Tc[2:n-1]) - m) * m 
    dnl[0] = dnl[n-1] = 0.0;
    for (i = 1; i < (int)n-1; i++ )
        dnl[i] = (Tc[i+1] - Tc[i] - m) * m ;

    Find_ADC_worst_inl_error_f( results, dnl, n );

    results[9]  = vm + (vp - vm) / Sval * Hc[0] ;
    results[10] = vm + (vp - vm) / Sval * Hc[ n-2 ] ;

    results[10] = vm + (vp - vm) / Sval * Hc[ n-2 ] ;

    results[8]  = (results[10] - results[9]) / (float)( n - 2 ) * m ;

    results[11] = b * results[8] ;

    // Post Processing 
    free( tally ) ;
    free( Hc ) ;
    free( Tc ) ;
    free( Tci ) ;
   
    }
//===END BEST FIT AND LINEAR FUNCTION=============================================
//================================================================================

/*
float SNHR (int numPoints, int toneBin, float *magSpec)//float *powerSpec)
{
    float local_snhr_dB  = 0.0;
	float sumSquare = 0.0, sum = 0.0;
    int bin = 0, tempBin = 0, i = 0;
	//float *arraySNHRTone = new float[numPoints];    
	for(bin = 1, i = 0; bin < numPoints/2; bin++, i++)
	{
		if(bin % toneBin != 0)//do not sum the fundamental and harmonic
		{
			if((((numPoints) - bin)% toneBin) !=0) //do not sum alias harmonic
			{	
				sumSquare += magSpec[bin] * magSpec[bin]; //use for magFFT
				//sum += powerSpec[bin];
				//arraySNHRTone[bin] = powerSpec[bin]; //add for debug
			}
		}
	}
	local_snhr_dB = (float)(20 * log10(magSpec[toneBin]/sqrt(sumSquare)));
	//local_snhr_dB = (float)(10 * log10(powerSpec[toneBin]/sqrt(sum)));
    //delete(arraySNHRTone);
	return (local_snhr_dB);
}*/

 //================================================================
 /*if (dataSave)
/*
//======================================
unsigned long Read_dds_register (int slot, int chan, id, reg, data)
-------------------------------------------------------
    DDS_DAT0  = 16#20
    DDS_DAT1  = 16#21
    DDS_DAT2  = 16#22
    DDS_DAT3  = 16#23
    DDS_INST  = 16#24
    DDS_STAT  = 16#25
    DDS_CTRL  = 16#26
    DDS_IORST = 16#27
    DDS_IOUPD = 16#28


in_out word:  data[4]

local

   word:  offs = 0
   word:  inst = 0
   word:  stat = 0

endlocal

body

    offs = id * DDS_OFFSET
    Write_register (slot, chan, (DDS_IORST + offs), 0)
    dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_H + chanAdrOffset, 0);
    
    inst = (16#80 | reg)  -- read cycle
    Write_register (slot, chan, (DDS_INST + offs), inst)
    dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_H + chanAdrOffset, 0);
    
	wait (10ms)  -- why is this needed????? INVESTIGATE !!!!

    -- Wait for busy flag to go down:
    stat = 1
    while (stat == 1) do
        Read_register (slot, chan, DDS_STAT, stat)
		dighsb->ReadRegister(slot, DDS_STAT, stat, 0);
	endwhile

    data = 0

	dighsb->WriteRegister(slot, (DDS_DAT0 + offs), data[1], 0);
	dighsb->WriteRegister(slot, (DDS_DAT1 + offs), data[2], 0);
	dighsb->WriteRegister(slot, (DDS_DAT2 + offs), data[3], 0);
	dighsb->WriteRegister(slot, (DDS_DAT2 + offs), data[4], 0);

    Read_register (slot, chan, (DDS_DAT0 + offs), data[1])
    Read_register (slot, chan, (DDS_DAT1 + offs), data[2])
    Read_register (slot, chan, (DDS_DAT2 + offs), data[3])
    Read_register (slot, chan, (DDS_DAT3 + offs), data[4])

endbody
*/

//====Average Data====================================================
void UTPAverage(int numUTP, int numPoints, float *inArray, float *outArray)
{
  int count = 0;
  int startDex = 0;
  int stopDex = (int)(numPoints/numUTP);
  int stepDex = 1;
  int tempPoint = numPoints/(int)(2*numUTP);
  int utpSize   = stopDex;
  float *tmpArray2 = new float[utpSize];

  for(count = 0; count <numUTP; count++)
  {
    if(count == 0)
    {
      ArrayGetVals(numPoints, startDex, stopDex, stepDex, inArray,outArray);
      float *MagTemp  = new float[tempPoint];//add to debug
		  LogdBm(utpSize,50, outArray ,MagTemp); 
      delete [] MagTemp;
    }
    else
    {
      ArrayGetVals(numPoints, startDex, stopDex, stepDex, inArray,tmpArray2);     
      float *MagTemp  = new float[tempPoint];//add to debug
      LogdBm(utpSize,50, tmpArray2 ,MagTemp); 		 
      ArrayAddition(utpSize, outArray, tmpArray2 , outArray); //add temp2 to outArray & return outArray
      LogdBm(utpSize,50, outArray ,MagTemp); 
      delete [] MagTemp;
    }
    startDex = stopDex;
    stopDex  = startDex + utpSize; 
  }
  ArrayScalarMultiply (utpSize, outArray, 1.0/(float)numUTP ,outArray);
  delete [] tmpArray2;
}

//====================================================================
//====================================================================
//SEARCH value in array
template <class T>
int searchElementUpTemplate(T *inArray, int count, T element)
{
	int len = count; //sizeof(inArray) / (float)(sizeof(*inArray);
	int i = 0;
	int tempCount = 0;
	for(i = 0; i<len; i++)
	{
		if(inArray[i] != element)
		{
			tempCount = i;
			return (tempCount-1);
		}
	}
	return -999999;	
}
template <class T>
int searchElementDownTemplate(T *inArray,int count, T element)
{
	int len = count ;//sizeof(inArray) / sizeof(*inArray);
	int i = 0;
	int tempCount = 0;
	for(i = len; i>0; i--)
	{
		if(inArray[i] != element)
		{
			tempCount = i;
			return (tempCount-1);
		}
	}
	return -999999;
}
//------------------------------------------------------------------------------------
int searchElementUp(unsigned long *inArray, int count, unsigned long element)
{
	return(searchElementUpTemplate(inArray, count, element));
}
int searchElementUp(long *inArray, int count, long element)
{
	return(searchElementUpTemplate(inArray, count, element));
}
int searchElementUp(unsigned int *inArray, int count, unsigned int element)
{
	return(searchElementUpTemplate(inArray, count, element));
}
int searchElementUp(int *inArray, int count, int element)
{
	return(searchElementUpTemplate(inArray, count, element));
}

//------------------------------------------------------------------------------
int searchElementDown(unsigned long *inArray, int count, unsigned long element)
{
	return(searchElementDownTemplate(inArray, count, element));
}
int searchElementDown(long *inArray, int count, long element)
{
	return(searchElementDownTemplate(inArray, count, element));
}
int searchElementDown(unsigned int *inArray, int count, unsigned int element)
{
	return(searchElementDownTemplate(inArray, count, element));
}
int searchElementDown(int *inArray, int count, int element)
{
	return(searchElementDownTemplate(inArray, count, element));
}
//===Group Delay===============================================================
float singleTonePhase(int N, int M, float *inArray, bool degree, bool unWrap)
{
	//finf phase of capture waveform
	float *phaseArray1 = new float[(int)((float)N/2)+1];
	PhaseResponse(N, inArray ,phaseArray1, unWrap);			
	//calculate phase
	float phase = phaseArray1[M];
	if(degree == true)
	{
		phase = phase * 180.0/DSP_PI; 
	}
	delete [] phaseArray1;
	return phase;
}

void multiTonePhase(int N, int numTones, double sampleFreq,  float *inArray, float *outArray, float *outTone, bool degree, bool unWrap)
{
	double toneFreq = 0.0;
	int resolution  = sampleFreq/N;
	int M = 0;
	int n = 0;
	//find phase of capture waveform
	float *phaseArray1 = new float[(int)((float)N/2)+1];
	PhaseResponse(N, inArray ,phaseArray1, unWrap);			

	//calculate toneBin then phaseArray
	for(n = 1; n<numTones; n++)
	{
		toneFreq = (double)n*(double)resolution;
		M  = CalculateBin(N, sampleFreq, &toneFreq);
		outTone[n] = (float)toneFreq;
		outArray[n] = phaseArray1[M];
		if(degree == true)
		{
			outArray[n] = phaseArray1[M] * 180.0/DSP_PI; 
		}
	}
	delete [] phaseArray1;
}


void groupDelay(int size, float *inArrayPhase, float *inArrayFreq, float *outGroupDelay, float *outfreqPoint)
{
	float *tempPhaseDelta = new float[size];
	float *tempOmegaDelta = new float[size]; //degree_per_second
	tempPhaseDelta[0]     = 0;
	tempOmegaDelta[0]     = 0;
	int i = 0;
	int j = 1;
	for(i = 0 , j = 1; i<size; i++, j++)
	{
		if((inArrayPhase[i+1]>inArrayPhase[i]) &&((inArrayPhase[i+1] - inArrayPhase[i])>180)) 
		{
			tempPhaseDelta[j] = inArrayPhase[i+1] - inArrayPhase[i] - 360; 
		}
		else
		{
			tempPhaseDelta[j] = inArrayPhase[i+1] - inArrayPhase[i];
		}
		tempOmegaDelta[j]= (inArrayFreq[i+1] - inArrayFreq[i])*360;  //degree_per_second
		outGroupDelay[j] = -1*(tempPhaseDelta[j]/tempOmegaDelta[j]);
		outfreqPoint [j] = (inArrayFreq[i+1] - inArrayFreq[i])/2 + inArrayFreq[i];
	}
}

void insertionLoss(int size, float *ArrayRef, float *ArrayMeas, float *outArray)
{
	int i = 0;
	for( i = 0; i<size; i++)
	{
		outArray[i] = ArrayRef[i] - ArrayMeas[i]; 
	}
}

#define deg2rad MLIB_PI/180
void MultitoneGenLocal (int numPoints, int numTones, int *toneSet, float phaseOffset  ,float *outArray)
{
// This function uses the Neuman-Schroeder method for multitone generation with minimal
	// crest factor.
	float	*tempArray1;
	tempArray1 = new float[numPoints+1];

	ArrayZero(numPoints,tempArray1);

	float amp;
	float phase, phaseRad;
	int i;
	tempArray1[0] = 0.0;
	tempArray1[1] = 0.0;
	//amp = (float)(numPoints/2.0)/sqrt((float)(numTones));
	amp = sqrt(2.0) *(1.0/sqrt((float)numTones)) / 1.0 ;
	for (i=0; i<numTones; i++)
	{	
		phase = (180.0*(float)(i-1)*(float)(i-1)/(float)(numTones));
		phase = phaseOffset - phase;
		//---Normalize phase to a range <0..-360deg>
		float normPhase = (float)((int)(abs(phase/360.0)));
		phase = phase + normPhase*360.0; //deg
		phaseRad = phase * deg2rad;
		tempArray1[abs(toneSet[i])*2]   = amp*(float)cos(phaseRad);
		tempArray1[abs(toneSet[i])*2+1] = amp*(float)sin(phaseRad);
	}

	RIFFT (tempArray1, outArray, numPoints);
	delete [] tempArray1;
}

//--------------------------------------------------------------------
void idealSine(int inPoints, int bin, float*inArray , float *outArray)
{
bool vrms = false;
bool unWrap = false;
int  numCycles = 0;
float *magArray    = new float[inPoints/2];
float *phaseArray  = new float[inPoints/2];
float *localTempArray = new float[inPoints];
float *localTempArray2 = new float[inPoints];
float phaseDegs = 0.0;
float ampVpk    = 0.0;
float rmsVolts  = 0.0;
float minRms    = 100000.0;
int minIndex    = 0;

ampVpk = (Rms(0, inPoints, inArray)) * (float)(sqrt(2.0));
Magfft(inPoints, vrms, inArray ,magArray); // vrms = false
ArrayExtrema((bin-10), (bin+10), magArray ,localTempArray);
PhaseResponse(inPoints, inArray ,phaseArray, unWrap); // unwrap = false
phaseDegs = (float)(180.0*(double)phaseArray[bin]/MLIB_PI);
ampVpk = localTempArray[0];//magArray[bin];
numCycles = bin;
CosineGen(inPoints, numCycles, ampVpk, phaseDegs, outArray );
//int stopCount = (int)(inPoints/1000);
//for(int i = 0; i< stopCount; i++)
//{
//	ArrayShift(inPoints,i,outArray,localTempArray);
//	ArraySubtraction (inPoints, inArray, localTempArray,localTempArray2);
//	rmsVolts = Rms(0, inPoints, localTempArray2);
//	if(rmsVolts<minRms)
//	{
//		minRms = rmsVolts;
//		minIndex = i;
//	}
//}
//	ArrayShift(inPoints,minIndex,outArray,outArray);


delete[] magArray;
delete[] phaseArray;
delete[] localTempArray;
delete[] localTempArray2;

}
//===Calculate Noise Power=====
float noisePower (int numPoints, int toneBin, float *magSpec, int startBin)//float *powerSpec)
{
    float local_noise_dB  = 0.0;
	float sumSquare = 0.0, sum = 0.0;
    int bin = 0, tempBin = 0, i = 0;
	//float *arraySNHRTone = new float[numPoints];    
  if(startBin == NULL){startBin = 1;}
  for(bin = startBin, i = 0; bin < numPoints/2; bin++, i++)
	{
		if(bin % toneBin != 0)//do not sum the fundamental and harmonic
		{
			if((((numPoints) - bin)% toneBin) !=0) //do not sum alias harmonic
			{	
				sumSquare += magSpec[bin] * magSpec[bin]; //use for magFFT
				//sum += powerSpec[bin];
				//arraySNHRTone[bin] = powerSpec[bin]; //add for debug
			}
		}
	}
	local_noise_dB = (float)(20 * log10(sqrt(sumSquare)));
	//local_snhr_dB = (float)(10 * log10(powerSpec[toneBin]/sqrt(sum)));
    //delete(arraySNHRTone);
	return (local_noise_dB);
}
//---------------------------------------------------
/*
void compareArray(inArray, outArray, errArray)
{
void ArraySubtraction (int inPoints, double *inArray1, double *inArray2 ,double *outArray);
}


//*/



/*


}


   //find a best-fit sine to match captured waveform:
   float    offset  = a
   avg (f_samples)
        amplitude  = sqr(2.) * rms(f_samples - offset)
        sine_value = ((f_samples[1] - offset) / amplitude)

        if (abs (sine_value) > 1.) then
            phase1 = 0 rad
        else
            phase1 = asn (sine_value)
        endif
        phase2 = PI - phase1
    
        phase = phase1
        for i = 0 to N-1 do
            f_sine1[i+1] = amplitude * sin ((TWOPI * float (dig_M) * float (i) / float (dig_N)) + phase) + offset
        endfor
        error1 = sumsq (f_samples - f_sine1)
    
        phase = phase2
        for i = 0 to N-1 do
            f_sine2[i+1] = amplitude * sin ((TWOPI * float (dig_M) * float (i) / float (dig_N)) + phase) + offset
        endfor 
        error2 = sumsq (f_samples - f_sine2)
    
        if (error1 < error2) then
            phase = phase1
            f_sine = f_sine1
        else
            phase = phase2
            f_sine = f_sine2
        endif
    
        f_plot[1] =  5.e-3 -- upper plot limit
        f_plot[2] = -5.e-3 -- lower plot limit
        f_diff = f_samples - f_sine

        wait (1us) --<-- break here

    endif
*/
