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




extern "C" TESTAPP_API void Demo() 

{
	CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	 
	int awgSlot = GetSlotNumber(AWGHSB);
	int digSlot = GetSlotNumber(DIGHSB);
	int   digChan  = tester->GetParmInt("DIGCHANNEL");
	int   awgChan  = tester->GetParmInt("AWGCHANNEL");; 
//	BOOL  dualChan = tester->GetParmBool("DUAL_CHAN");
	bool  dut_conn = tester->GetParmBool("DUT_CONN");
	
	//awg coax path did not have valid cal factor yet, use norminal
	bool boardCal = tester->GetParmBool("BOARD_CAL");
	if(boardCal == false)
	{
		StiAwgHsbBoard   *board = NULL;
		board = awghsb->GetBoard(awgSlot);
		board->SetCalibrated(CCV_NOT_RUN);
	}

	double startFreq = 1e6*(tester->GetParmFloat("START_FREQ"));
	double stopFreq  = 1e6*(tester->GetParmFloat("STOP_FREQ"));
	double stepFreq  = 1e6*(tester->GetParmFloat("STEP_FREQ"));
  
	float upLimit = 80;
	float loLimit = 57;

	float value;
	CString chStr = "Channel 1";
    if(awgChan == 2) {chStr = "Channel 2 ";}
	CString str;

	double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[50];
	char  spectrumFolder[512];
	char  serBuff[50];

	//==get board infor then open folder and save to a file
	StiFlashHeader  awghsbHeader;
	if (awghsb->ReadEEPromHeader(awgSlot, awghsbHeader) != STISTATUS_ERROR)
	{
		sprintf(serBuff,"%9s", awghsbHeader.GetSerialNumber());	
	}
	sprintf(spectrumFolder,"%s%s%d",strName,"_ch",awgChan);	
	sprintf(fileSave,"%s%s%s%d",strNote,strName,"_ch",awgChan);			

	FILE *fileHandleSave = openFolderFileSave(awgSlot, fileSave, AWGHSB);//openSaveFile(fileName);
	fprintf(fileHandleSave,"\nTESTING DIG FILTER with AWG SOURCE\n");
	printBoardInforToFile(awgSlot, fileHandleSave, AWGHSB);
	printBoardInforToFile(digSlot, fileHandleSave, DIGHSB);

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

	int binResolution = tester->GetParmInt("BIN_RESOLUTION");//300;
	double awgFs      = 245.76e6;
	unsigned int awgN = (240 * 1024);
	awgN = (int)(awgFs/ binResolution);
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_COAX_SYS;//AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_DUT_DIFF_A;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_100MHZ;
	double awgRange             = 0.5;	//user for coax path

	//setup Dig variable 
	
	double digFs      = 105e6;
	unsigned int digN = 105000;
	digN = (int)(digFs /binResolution);
	if (digN > ARRAY_SIZE)
	{
		return; // Number of samples too large!!!
	}

	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_GND,0.0);
	DIGHSB_RANGE digRange       = DIGHSB_RANGE_1_25V;//DIGHSB_RANGE_875MV;//   //gain x1
	DIGHSB_CONN_TYPE digConnect = DIGHSB_CONN_COAX_SYS;//DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_DUT_DIFF_A; //DIGHSB_CONN_ABUS_SE_P;//DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER digFilter     = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_BYPASS; ////DIGHSB_FILTER_22MHZ;// //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	

	int newSizeArray   = tester->GetParmInt("SIZE_ARRAY");//4; //sizeArray; 
	//CalculateInputM (awgN, awgFs, startFreq, stopFreq, stepFreq, mArray, ftArray);
	//ftArray[0] = 500e3;  
	//mArray[0] = (int) (ftArray[0]/binResolution);
	ftArray[0] = 1e6;  
	mArray[0] = (int) (ftArray[0]/binResolution);

	//ftArray[1] = 1e6;  
	//mArray[1] = (int) (ftArray[1]/binResolution);
	ftArray[1] = 5e6; 
	mArray[1] = (int) (ftArray[1]/binResolution);
	ftArray[2] = 10e6; 
	mArray[2] = (int) (ftArray[2]/binResolution);
	
    int coaxIndx = 0;
    for(coaxIndx = 0; coaxIndx<=0; coaxIndx++) //system coax and cal coax(not run for now)
	{
 	    str.Format("%s_%s%s%d", COAX_CONNECTION[coaxIndx], AWG_FILTERS[1], " Chan ", awgChan);
		tester->DLog(AUTONUM, str); 
		fprintf(fileHandleSave,"\nDig Path %s, %s%d%s\n",COAX_CONNECTION[coaxIndx]," Channel", digChan,AWG_FILTERS[1]  );//
		fprintf(fileHandleSave,"\nAwg Path %s, %s%d%s\n",COAX_CONNECTION[coaxIndx]," Channel", awgChan,AWG_FILTERS[1]);//
		//coaxIndx = 0; //setup coax user for Demo 08/22/2006 will remove this line
		awgConnect =  AWGHSB_COAX_MAP[coaxIndx];
		//awgRange   = 1.25;	
		//awgConnect = AWGHSB_CONN_DUT_SE_P_B;//AWGHSB_CONN_DUT_DIFF_A;
		digConnect =  DIGHSB_COAX_MAP[coaxIndx];
		if(dut_conn == true)
		{
			awgRange   = 1.25;	
			digConnect = DIGHSB_CONN_DUT_DIFF_B;
			awgConnect = AWGHSB_CONN_DUT_DIFF_B;
		}
		AwgSourceWaveArrayToDig (awgSlot, awgChan, awgConnect, awgRange, awgFilter, awgN, awgFs, ftArray, mArray, 
									digSlot, digChan, digConnect, digRange, digFilter, digN, digFs,  
				                    Ampl, thddB, sinaddB, snhrdB, sfdrdB, newSizeArray, spectrumFolder);

		//fprintf(fileHandleSave,"\n\nTESTING coax %s\n",COAX_CONNECTION[coaxIndx]);//header of each section of dig filter
		fprintf(fileHandleSave,"\nInputFreq(MHz)\tFundMag(dBm)\THDdB\tSINADdB\tSNHRdB\tSFDRdBc\n");

		int i = 0;
		for(i = 0; i<newSizeArray; i++)
		{
			fprintf(fileHandleSave,"%8.5lf\t%7.3lf\t\t%7.3lf\t%7.3lf\t%7.3lf\t%7.3lf\n",ftArray[i]/1e6, Ampl[i], thddB[i],sinaddB[i], snhrdB[i], sfdrdB[i] );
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
	
	fclose(fileHandleSave);
}
