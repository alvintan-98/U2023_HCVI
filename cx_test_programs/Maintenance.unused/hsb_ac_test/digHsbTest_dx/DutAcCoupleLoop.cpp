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




extern "C" TESTAPP_API void DutAcCoupleLoop() 

{
	CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");

		 
	int awgSlot = GetSlotNumber(AWGHSB);
	int digSlot = GetSlotNumber(DIGHSB);
	int   digChan  = tester->GetParmInt("DIGCHANNEL");
	int   awgChan  = tester->GetParmInt("AWGCHANNEL");; 
	BOOL  dualChan = tester->GetParmBool("DUAL_CHAN");
	int debugIndex = tester->GetParmInt("START_RANGE");
	int stopRIndex = tester->GetParmInt("STOP_RANGE");

	int   BinResolution = tester->GetParmInt("BIN_RESOLUTION");; 
	double startFreq = 1e6*(tester->GetParmFloat("START_FREQ"));
	double stopFreq  = 1e6*(tester->GetParmFloat("STOP_FREQ"));
	double stepFreq  = 1e6*(tester->GetParmFloat("STEP_FREQ"));
  
	float upLimit = 80;
	float loLimit = 57;

	CString chStr;
	CString str;
	chStr = "Channel 1 ";
	double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[50];
	char  spectrumFolder[512];
	char  serBuff[50];

	StiFlashHeader  awghsbHeader;
	if (awghsb->ReadEEPromHeader(awgSlot, awghsbHeader) != STISTATUS_ERROR)
	{
		sprintf(serBuff,"%9s", awghsbHeader.GetSerialNumber());	
	}

	//loop on range 
	double awgRange       = 1.25;	
	DIGHSB_RANGE digRange = DIGHSB_RANGE_MAP[11]; //DIGHSB_RANGE_2_5V;   //gain x1
	int rIndex = 13;
	int rStop  = stopRIndex;
	for(rIndex = debugIndex; rIndex >=rStop; rIndex --)
	{
		awgRange = AWGHSB_RANGE_MAP[rIndex];
		digRange = DIGHSB_RANGE_MAP[rIndex];
		//==get board infor then open folder and save to a file
		sprintf(spectrumFolder,"%s%s%s%d",strName,DIGHSBRANGE[rIndex],"_ch",awgChan);	
		sprintf(fileSave,"%s%s%s%s%d",strNote,strName,DIGHSBRANGE[rIndex],"_ch",awgChan);			

		FILE *fileHandle = openFolderFileSave(awgSlot, fileSave, AWGHSB);//openSaveFile(fileName);
		fprintf(fileHandle,"\nTESTING DIG FILTER with AWG SOURCE\n");
		printBoardInforToFile(awgSlot, fileHandle, AWGHSB);
		printBoardInforToFile(digSlot, fileHandle, DIGHSB);

		//setup Awg variable 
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
		AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_DUT_DIFF_A; //AWGHSB_CONN_DUT_SE_P_A;//AWGHSB_CONN_COAX_USER;
		AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_100MHZ;
		
		//setup Dig variable 
		double digFs      = 102.4e6; //104e6;
		unsigned int digN = (unsigned int)(digFs/BinResolution);//105000;
	    
		//use external awg clock for dig OR EXTERNAL DIG FOR AWG-------
		bool ext = true;  //this is add to debug dig with external clock
		ext      = (tester->GetParmBool("EXT_CLK") != FALSE);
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
		DIGHSB_CONN_TYPE digConnect = DIGHSB_CONN_DUT_A_AC_COUPLED; //DIGHSB_CONN_DUT_DIFF_A; //DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_ABUS_SE_P;//DIGHSB_CONN_COAX_USER;
		DIGHSB_FILTER digFilter     = DIGHSB_FILTER_BYPASS; //DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_40MHZ;////DIGHSB_FILTER_22MHZ;// //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

		fprintf(fileHandle,"\nDig Connect Path %s\n",DUT_CONNECTION[digConnect]);//diff dut_A connect
		fprintf(fileHandle,"\nAwg Connect Path %s\n",DUT_CONNECTION[digConnect]);//diff dut_A connect
		int flIndx = 0;
		for(flIndx = 1; flIndx<(VER_FILTERS-3); flIndx++) //begin with 50MHz filter
		{
			//Use to verify AWG up to it filter cut off frequency
			awgFilter = AWG_FILTER_MAP[flIndx];//select AWG filter 
			//stopFreq  = AWGPASSBAND[flIndx];   //setup stop freq for it each AWG filters 
			int newSizeArray   = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
			CalculateInputM (awgN, awgFs, startFreq, stopFreq, stepFreq, mArray, ftArray);
			str.Format("%s, awgFilter=%s, awgRange=%f, digRange=%s, %s%d", DUT_CONNECTION[digConnect], AWG_FILTERS[flIndx], awgRange,DIGHSBRANGE[rIndex]," Chan ", awgChan);

			tester->DLog(AUTONUM, str); 

			AwgSourceWaveArrayToDig (awgSlot, awgChan, awgConnect, awgRange, awgFilter, awgN, awgFs, ftArray, mArray, 
										digSlot, digChan, digConnect, digRange, digFilter, digN, digFs,  
										Ampl, thddB, sinaddB, snhrdB, sfdrdB, newSizeArray, spectrumFolder);

			fprintf(fileHandle,"\n\nTESTING awg loop back on Dut AwgFILTER %s DigFilter %s\n",AWG_FILTERS[flIndx], FILTERS[0]);//header of each section of dig filter
			fprintf(fileHandle,"\nInputFreq(MHz)\tFundMag(dBm)\tTHDdB\tSINADdB\tSNHRdB\tSFDRdBc\n");

			int i = 0;
			for(i = 0; i<newSizeArray; i++)
			{
				fprintf(fileHandle,"%8.5lf\t%7.3lf\t\t%7.3lf\t%7.3lf\t%7.3lf\t%7.3lf\n",ftArray[i]/1e6, Ampl[i], thddB[i],sinaddB[i], snhrdB[i], sfdrdB[i] );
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
		awghsb->BoardInit(awgSlot, true, true);
		dighsb->BoardInit(digSlot);
	}
}
