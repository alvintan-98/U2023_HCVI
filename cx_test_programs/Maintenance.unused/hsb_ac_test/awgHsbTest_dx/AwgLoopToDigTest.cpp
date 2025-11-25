// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"
#include "DspHsbCommon.h"
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




extern "C" TESTAPP_API void AwgLoopToDigTest() 

{
	CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");

		 
	int awgSlot = GetSlotNumber(AWGHSB);
	int digSlot = GetSlotNumber(DIGHSB);
	int   digChan  = tester->GetParmInt("DIGCHANNEL");
	int   awgChan  = tester->GetParmInt("AWGCHANNEL");; 
//	BOOL  dualChan = tester->GetParmBool("DUAL_CHAN");

	//float clkWait  = tester->GetParmFloat("ClockWait");
	//int   stopLoop = tester->GetParmInt("StopLoop");
  
  
	float upLimit = 80;
	float loLimit = 56;

	STEPREG readData  = 0x0;
	STEPREG readData1 = 0x0;
	STEPREG readData2 = 0x0;

	float value;
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[50];
	char  specFolder[30];

	//==get board infor then open folder and save to a file
	sprintf(specFolder,"%s%s",strName,awgChan);			
	sprintf(fileSave,"%s%s%s%d",strNote,strName,"_ch",awgChan);			

	FILE *fileHandle = openFolderFileSave(awgSlot, fileSave, AWGHSB);//openSaveFile(fileName);
	fprintf(fileHandle,"\nTESTING DIG FILTER with AWG SOURCE\n");
	printBoardInforToFile(awgSlot, fileHandle, AWGHSB);
	printBoardInforToFile(digSlot, fileHandle, DIGHSB);

	//setup Awg variable 
	double startFreq= 1e6; 
	double stopFreq = 120e6;
	double stepFreq = 1e6;
	int sizeArray   = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
	double *ftArray = new double[sizeArray];
	double *Ampl	  = new double[sizeArray];
    float  *thddB   = new float[sizeArray];
    float *sinaddB  = new float[sizeArray];
    float *snhrdB   = new float[sizeArray];
    float *sfdrdB   = new float[sizeArray];
	int   *mArray   = new int [sizeArray];

	unsigned int awgN = (240 * 1024);
	double awgFs      = 245.76e6;
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_DUT_DIFF_A; //AWGHSB_CONN_DUT_SE_P_A;//AWGHSB_CONN_COAX_USER;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_50MHZ;//AWGHSB_FILTER_100MHZ;
	double awgRange             = 1.25;	
	CalculateInputM (awgN, awgFs, startFreq, stopFreq, stepFreq, mArray, ftArray);

	//setup Dig variable 
	unsigned int digN = 105000;
	double digFs      = 105e6;

	if (digN > ARRAY_SIZE)
	{
		return; // Number of samples too large!!!
	}


	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_GND,0.0);
	DIGHSB_RANGE digRange       = DIGHSB_RANGE_2_5V;   //gain x1
	DIGHSB_CONN_TYPE digConnect = DIGHSB_CONN_DUT_DIFF_A; //DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_ABUS_SE_P;//DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER digFilter     = DIGHSB_FILTER_22MHZ;////DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

	fprintf(fileHandle,"\nDig Path %s, %s\n",DUT_CONNECTION[2]);//
	fprintf(fileHandle,"\nAwg Path %s, %s\n",DUT_CONNECTION[2]);//
	int flIndx = 0;
    for(flIndx = 0; flIndx<(VER_FILTERS-1); flIndx++) 
	{
		digFilter = FILTER_MAP[flIndx];
		AwgSourceWaveArrayToDig (awgSlot, awgChan, awgConnect, awgRange, awgFilter, awgN, awgFs, ftArray, mArray, 
									digSlot, digChan, digConnect, digRange, digFilter, digN, digFs,  
				                    Ampl, thddB, sinaddB, snhrdB, sfdrdB, sizeArray, specFolder);

		fprintf(fileHandle,"\n\nTESTING digFILTER %s\n",FILTERS[flIndx]);//header of each section of dig filter
		fprintf(fileHandle,"\nInputFreq(MHz)\tFundMag(dBm)\THDdB\tSINADdB\tSNHRdB\tSFDRdBc\n");

		int i = 0;
		for(i = 0; i<sizeArray; i++)
		{
			fprintf(fileHandle,"%8.5lf\t%7.3lf\t\t%7.3lf\t%7.3lf\t%7.3lf\t%7.3lf\n",ftArray[i]/1e6, Ampl[i], thddB[i],sinaddB[i], snhrdB[i], sfdrdB[i] );
		}
	}
	tester->WaitmSec(50);
	delete [] Ampl;
	delete [] thddB;
    delete [] sinaddB;
    delete [] snhrdB;
	delete [] sfdrdB;
	delete [] mArray;
	delete [] ftArray;
	fclose(fileHandle);
}
