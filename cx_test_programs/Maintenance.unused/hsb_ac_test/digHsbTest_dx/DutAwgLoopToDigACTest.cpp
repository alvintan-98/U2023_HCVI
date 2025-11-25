// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




extern "C" TESTAPP_API void DutAwgLoopToDigACTest() 

{
	CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	BOOL dig_Test   = tester->GetParmBool("DIG_TEST"); //if dig under test, digTest == true
		 
	int awgSlot = GetSlotNumber(AWGHSB);
	int digSlot = GetSlotNumber(DIGHSB);
	int   digChan  = tester->GetParmInt("DIGCHANNEL");
	int   awgChan  = tester->GetParmInt("AWGCHANNEL");
//	BOOL  dualChan = tester->GetParmBool("DUAL_CHAN");

	int BinResolution = tester->GetParmInt("BIN_RESOLUTION");; 
	double startFreq  = 1e6*(tester->GetParmFloat("START_FREQ"));
	double stopFreq   = 1e6*(tester->GetParmFloat("STOP_FREQ"));
	double stepFreq   = 1e6*(tester->GetParmFloat("STEP_FREQ"));
  
	float upLimit = 80;
	float loLimit = 57;

	CString str;
	CString chStr;
	chStr = "Channel 1 ";
	char comment[128];
	float value;
	double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[50];
	char  spectrumFolder[512];
	char  serBuff[50];

	StiFlashHeader  awghsbHeader, dighsbHeader;
	FILE *fileHandle;
	if(dig_Test) //test DIG with golden AWG
	{
		if (dighsb->ReadEEPromHeader(digSlot, dighsbHeader) != STISTATUS_ERROR)
		{
			sprintf(serBuff,"%9s", dighsbHeader.GetSerialNumber());	
		}
		sprintf(spectrumFolder,"%s%s%d",strName,"_ch",digChan);	
		sprintf(fileSave,"%s%s%s%d",strNote,strName,"_ch",digChan);			
		fileHandle = openFolderFileSave(digSlot, fileSave, DIGHSB);//openSaveFile(fileName);
	}
	else //test AWG with golden DIG
	{
		//==get board infor then open folder and save to a file
		if (awghsb->ReadEEPromHeader(awgSlot, awghsbHeader) != STISTATUS_ERROR)
		{
			sprintf(serBuff,"%9s", awghsbHeader.GetSerialNumber());	
		}
		sprintf(spectrumFolder,"%s%s%d",strName,"_ch",awgChan);	
		sprintf(fileSave,"%s%s%s%d",strNote,strName,"_ch",awgChan);			
		fileHandle = openFolderFileSave(awgSlot, fileSave, AWGHSB);//openSaveFile(fileName);
	}
	fprintf(fileHandle,"\nTESTING DIG with AWG\n");
	printBoardInforToFile(awgSlot, fileHandle, AWGHSB);
	printBoardInforToFile(digSlot, fileHandle, DIGHSB);

	//setup variable and variable array for result 
	//double tempStopFreq = 125e6; //force to highest to to allocate enough array size
	//if(stopFreq <tempStopFreq){stopFreq = tempStopFreq;}
	//stopFreq = 122e6; //force to higest to allocate enough memory size for variable
	//float sizeTemp = ((stopFreq - startFreq)/stepFreq);
	//int sizeArray = ceil(sizeTemp);
	int sizeArray   = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
	double *ftArray = new double[sizeArray];
	double *Ampl	= new double[sizeArray];
    float  *thddB   = new float[sizeArray];
    float *sinaddB  = new float[sizeArray];
    float *snhrdB   = new float[sizeArray];
    float *sfdrdB   = new float[sizeArray];
	int   *mArray   = new int [sizeArray];

	memset(ftArray,  0, sizeof(double)*sizeArray); //fill array with 0
	memset(Ampl,   0, sizeof(double)*sizeArray); //fill array with 0
	memset(thddB,  0, sizeof(float)*sizeArray); //fill array with 0
	memset(sinaddB, 0, sizeof(float)*sizeArray); //fill array with 0
	memset(snhrdB,  0, sizeof(float)*sizeArray); //fill array with 0
	memset(sfdrdB,  0, sizeof(float)*sizeArray); //fill array with 0
	memset(mArray,  0, sizeof(float)*sizeArray); //fill array with 0

	double awgFs      = 245.76e6;
	unsigned int awgN = (unsigned int)(awgFs/BinResolution);//240*1024
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_100MHZ;
	double awgRange             = 1.25;	
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_DUT_DIFF_A; //AWGHSB_CONN_DUT_SE_P_A;//AWGHSB_CONN_COAX_USER;

	//setup Dig variable 
	double digFs      = 105e6; //52e6; //75e6; //104e6;
	unsigned int digN = (unsigned int)(digFs/BinResolution);//105000;

	//use external awg clock for dig----------------------------
	bool ext = true;  //this is add to debug dig with external clock
	ext      = tester->GetParmBool("EXT_CLK");
	if(ext == true)
	{
		awgFs = digFs;
		awgN  = (unsigned int)(awgFs/BinResolution);//240*1024
	}

	if (digN > ARRAY_SIZE)
	{
		return; // Number of samples too large!!!
	}

	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_GND,0.0);
	DIGHSB_RANGE digRange       = DIGHSB_RANGE_2_5V;   //gain x1
	DIGHSB_FILTER digFilter     = DIGHSB_FILTER_BYPASS; //DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_40MHZ;////DIGHSB_FILTER_22MHZ;// //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	DIGHSB_CONN_TYPE digConnect = DIGHSB_CONN_DUT_DIFF_A; //DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_ABUS_SE_P;//DIGHSB_CONN_COAX_USER;

	int dutConn = 0;
	int DutIndex = 0;
	for(dutConn = 0; dutConn <1; dutConn++)
	{
		if(dutConn == 0)
		{
			DutIndex = 2; //DIFF_A
		}
		else
		{
			DutIndex = 4; //SE_N_B
			awgRange = awgRange * 2; //if SE awgRange will multiply by 2 
		}

		digConnect = DIGHSB_DUT_MAP[DutIndex];//DIGHSB_CONN_DUT_DIFF_A; 
		awgConnect = AWGHSB_DUT_MAP[DutIndex];//AWGHSB_CONN_DUT_DIFF_A; //AWGHSB_CONN_DUT_SE_P_A;//AWGHSB_CONN_COAX_USER;
		fprintf(fileHandle,"\nDig Path %s range_%s",DUT_CONNECTION[DutIndex], DIGHSB_RANGES_CHAR[10]);//
		fprintf(fileHandle,"\nAwg Path %s range_%4.3fV",DUT_CONNECTION[DutIndex],awgRange);//
		int flIndx = 0;
		for(flIndx = 1; flIndx<(VER_FILTERS-3); flIndx++) //begin with 50MHz filter
		{
			//Use to verify AWG up to it filter cut off frequency
			awgFilter = AWG_FILTER_MAP[flIndx];//select AWG filter 
			//stopFreq  = AWG_PASS_BAND_FRQ[flIndx];   //setup stop freq for it each AWG filters 
			//float newSizeTemp = (stopFreq - startFreq)/stepFreq;
			//int newSizeArray  =  ceil(newSizeTemp);
			int newSizeArray   = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
			CalculateInputM (awgN, awgFs, startFreq, stopFreq, stepFreq, mArray, ftArray);
			
			sprintf(comment,"%s, awgLPF=%s, awgRange=%3.2f, %s", DUT_CONNECTION[DutIndex], AWG_FILTERS[flIndx],awgRange, DIGHSB_RANGES_CHAR[10]);
			tester->DLog(AUTONUM, comment);

			AwgSourceWaveArrayToDig (awgSlot, awgChan, awgConnect, awgRange, awgFilter, awgN, awgFs, ftArray, mArray, 
										digSlot, digChan, digConnect, digRange, digFilter, digN, digFs,  
										Ampl, thddB, sinaddB, snhrdB, sfdrdB, newSizeArray, spectrumFolder);

			fprintf(fileHandle,"\n\nTESTING AWG loop back to DIG, AwgFILTER_%s\n",AWG_FILTERS[flIndx]);//header of each section of dig filter
			fprintf(fileHandle,"\nInputFreq(MHz)\tFundMag(dBm)\tTHD(dB)\tSINAD(dB)\tSNHR(dB)\tSFDR(dBc)\n");

			float *FtoneArrTemp = new float[newSizeArray]; // use for debug with step plot
			int i = 0;
			for(i = 0; i<newSizeArray; i++)
			{
				fprintf(fileHandle,"%8.5lf\t%7.3lf\t\t%7.3lf\t%7.3lf\t\t%7.3lf\t\t%7.3lf\n",ftArray[i]/1e6, Ampl[i], thddB[i],sinaddB[i], snhrdB[i], sfdrdB[i] );
				FtoneArrTemp[i] = (float)ftArray[i];
			}
			delete[] FtoneArrTemp;
		}
	}
	tester->WaitmSec(50);
	delete [] ftArray;
	delete [] Ampl;
	delete [] thddB;
    delete [] sinaddB;
    delete [] snhrdB;
	delete [] sfdrdB;
	delete [] mArray;
	
	fclose(fileHandle);
}
