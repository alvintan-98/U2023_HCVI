// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "QBoxCal.h"
#include "CComplex.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define SRC_LEVEL -10.0
#define MEAS_LEVEL 6.0
typedef struct VNA_ACT_RECORD_t {
	double freq;
	complex  data;
} VNA_ACT_RECORD_t;
unsigned int nActVnaFreq;
static VNA_ACT_RECORD_t vnaActualData[3][20];

int findVnaDataIndex (double freq);
int readLoadsActualData(void);

extern "C" TESTAPP_API CCV_STATE ReturnLossCalibration() 
{   //Test Program Start 
    // Start writing your test program here.

//	if ( ! tester->GetUserParmBool("runStatus"))
	if ( runStatus != TRUE)
		return CCV_ABORTED;

	QBOX_PORT qBoxPort = getPort(tester->GetParmInt("qPort"));
	return ReturnLossCalibrationParams( qBoxPort); 
}

extern "C" TESTAPP_API CCV_STATE ReturnLossCalibrationParams(QBOX_PORT qBoxPort) 
{   //Test Program Start 
    // Start writing your test program here.
	char *yesNoStr = "\n\n** Press YES to continue ** \n\n** Press NO to abort calibration **";
	char promptStr[512];
	short res;

	bool testPassed = true;

	int i,index,mode;
	double qFreq;
	float result[2];
	float mLevel[5] = {20.0,10.0,-5.0,-15.0,-35.0};
	float sLevel[5] = {20.0,10.0,-5.0,-15.0,-35.0};
	char * modeStr[5] = { "REFL_THRU","PAD_THRU","PAD_AMP","AMP_THRU","AMP_AMP"};
	char tStr[200];
	RF16_PORT_RANGE1 range1[5]= { RF16_R1_REFL, RF16_R1_PAD, RF16_R1_PAD, RF16_R1_AMP, RF16_R1_AMP};
	RF16_PORT_RANGE2 range2[5]= {RF16_R2_PAD, RF16_R2_PAD, RF16_R2_AMP,RF16_R2_PAD,RF16_R2_AMP} ;

	rf16->SetQBoxFrequencyCount (numQBoxFreqs);

/*	if (tester->ModeVarExists("ReturnLossMeasureLevel"))
	{
		mLevel = tester->GetModeVarFloat("ReturnLossMeasureLevel");
	}
	else
	{
		mLevel = MEAS_LEVEL;
	}

	if (tester->ModeVarExists("ReturnLossSourceLevel"))
	{
		sLevel = tester->GetModeVarFloat("ReturnLossSourceLevel");
	}
	else
	{
		sLevel = SRC_LEVEL;
	}

*/

	nActVnaFreq = readLoadsActualData();

	complex measData[3][5][100];

//	if ( ! tester->GetUserParmBool("runStatus"))
	if ( runStatus != TRUE)
		return CCV_ABORTED;

	rf16->SetQBoxReflectionMeasureMode(0);
	sprintf(promptStr,"Put OPEN LOAD on Port %s", qPorts[qBoxPort],yesNoStr);
	res = tester->PromptBox(promptStr,PB_YESNO);
	if (res == PBR_CANCEL || res == PBR_NO)
	{	
		//tester->SetUserParm("runStatus",false);
		runStatus = FALSE;
		return CCV_ABORTED;
	}
	
	for ( mode = 0 ; mode < 5 ; mode++)
	{		
		for (i = 0 ; i < numQBoxFreqs; i++)
		{	
			qFreq = QBoxFreqs[i];
			rf16->MeasureQBoxReturnLossSetup(qBoxPort,sLevel[mode],mLevel[mode],qFreq);
			WaitmSec(100);
			rf16->MeasureQBoxReturnLoss(result);
			measData[0][mode][i].real = result[0];
			measData[0][mode][i].imag = result[1];
		}
	}
	
	sprintf(promptStr,"Put SHORT LOAD on Port %s", qPorts[qBoxPort],yesNoStr);
	res = tester->PromptBox(promptStr,PB_YESNO);
	if (res == PBR_CANCEL || res == PBR_NO)
	{
		//tester->SetUserParm("runStatus",false);
		runStatus = FALSE;
		return CCV_ABORTED;
	}
	for ( mode = 0 ; mode < 5 ; mode++)
	{	
		for (i = 0 ; i < numQBoxFreqs; i++)
		{
			qFreq = QBoxFreqs[i];
			rf16->MeasureQBoxReturnLossSetup(qBoxPort,sLevel[mode],mLevel[mode],qFreq);
			WaitmSec(100);
			rf16->MeasureQBoxReturnLoss(result);

			measData[1][mode][i].real = result[0];
			measData[1][mode][i].imag = result[1];
		}
	}
	
	sprintf(promptStr,"Put 50 OHM LOAD on Port %s", qPorts[qBoxPort],yesNoStr);
	res = tester->PromptBox(promptStr,PB_YESNO);
	if (res == PBR_CANCEL || res == PBR_NO)
	{
		//tester->SetUserParm("runStatus",false);
		runStatus = FALSE;
		return CCV_ABORTED;
	}

	for ( mode = 0 ; mode < 5 ; mode++)
	{	
		for (i = 0 ; i < numQBoxFreqs; i++)
		{
			qFreq = QBoxFreqs[i];
			rf16->MeasureQBoxReturnLossSetup(qBoxPort,sLevel[mode],mLevel[mode],qFreq);
			WaitmSec(100);
			rf16->MeasureQBoxReturnLoss(result);

			measData[2][mode][i].real = result[0];
			measData[2][mode][i].imag = result[1];
		}
	}
	

	CComplex rawData[3], actualData[3], errorTerms[3];

	for ( mode = 0 ; mode < 5 ; mode++)
	{
		for (i = 0 ; i < numQBoxFreqs; i++)
		{
			
			qFreq = QBoxFreqs[i];

			index = findVnaDataIndex(qFreq);
			
			actualData[0] = vnaActualData[0][index].data;
			actualData[1] = vnaActualData[1][index].data;
			actualData[2] = vnaActualData[2][index].data;

			mathLib.GetErrorTerms(rawData, actualData, errorTerms);
			RF16_RL_CAL_RECORD_t eterms;

			eterms.freq = qFreq;
			eterms.e00.real = errorTerms[0].Re();
			eterms.e00.imag = errorTerms[0].Im();
			eterms.e10e01.real = errorTerms[1].Re();
			eterms.e10e01.imag = errorTerms[1].Im();
			eterms.e11.real = errorTerms[2].Re();
			eterms.e11.imag = errorTerms[2].Im();

			rf16->SetQBoxReturnLossEterms( qBoxPort, range1[5],range2[5], qFreq,eterms);

			sprintf(tStr,"QBox Port %1s %s RL e00 Real Factor @ %8.3f MHz",qPorts[qBoxPort],modeStr[mode],qFreq/1e6);
			UINT slot = qBoxPort; // Fake slot/chan for the datalogger
			int  chan = 0;
			testPassed &= tester->DLog(AUTONUM, tStr, errorTerms[0].Re(),U_NULL,"",slot,chan);
			sprintf(tStr,"QBox Port %1s %s  RL e00 Imag Factor @ %8.3f MHz",qPorts[qBoxPort],modeStr[mode],qFreq/1e6);
			testPassed &= tester->DLog(AUTONUM, tStr, errorTerms[0].Im(),U_NULL,"",slot,chan);
			sprintf(tStr,"QBox Port %1s %s  RL e10e01 Real Factor @ %8.3f MHz",qPorts[qBoxPort],modeStr[mode],qFreq/1e6);
			testPassed &= tester->DLog(AUTONUM, tStr, errorTerms[1].Re(),U_NULL,"",slot,chan);
			sprintf(tStr,"QBox Port %1s %s  RL e10e01 Imag Factor @ %8.3f MHz",qPorts[qBoxPort],modeStr[mode],qFreq/1e6);
			testPassed &= tester->DLog(AUTONUM, tStr, errorTerms[1].Im(),U_NULL,"",slot,chan);
			sprintf(tStr,"QBox Port %1s %s  RL e11 Real Factor @ %8.3f MHz",qPorts[qBoxPort],modeStr[mode],qFreq/1e6);
			testPassed &= tester->DLog(AUTONUM, tStr, errorTerms[2].Re(),U_NULL,"",slot,chan);
			sprintf(tStr,"QBox Port %1s %s  RL e11 Imag Factor @ %8.3f MHz",qPorts[qBoxPort],modeStr[mode],qFreq/1e6);
			testPassed &= tester->DLog(AUTONUM, tStr, errorTerms[2].Im(),U_NULL,"",slot,chan);
		}
	}
  
//	for (i = 0 ; i < numQBoxFreqs; i++)
//	{
		
//		qFreq = QBoxFreqs[i];
//		rf16->SetQBoxReflectionMeasureMode(1);
//		rf16->MeasureQBoxReturnLossSetup(qBoxPort,-16.0,1876e6);
//		WaitmSec(100);
//		rf16->MeasureQBoxReturnLoss(result);

/*	rf16->SetQBoxReflectionMeasureMode(1);
	for ( mode = 0 ; mode < 5 ; mode++)
	{
		rf16->MeasureQBoxReturnLossSetup(qBoxPort,sLevel[mode],mLevel[mode],QBoxFreqs[1]);
		WaitmSec(100);
		rf16->MeasureQBoxReturnLoss(result);
	}
*/
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

int findVnaDataIndex (double freq)
{
    int ifound = -1;
	char textBuf[512];
    if (freq < vnaActualData[0][0].freq) 
	{
		sprintf(textBuf,"WARNING: cal freq %lf is below threshhold \n", freq);
		TraceMessage(textBuf);
		ifound = 0;
    }
	else if (freq > vnaActualData[0][nActVnaFreq - 1].freq)
	{
		sprintf(textBuf,"WARNING: cal freq %lf is above threshhold \n", freq);
		TraceMessage(textBuf);
		ifound = nActVnaFreq - 1;
    } 
	else 
	{
		for ( unsigned int i = 0;  i < nActVnaFreq;  i++ )
		{
			if ((freq >= vnaActualData[0][i].freq - 5e6) &&
				(freq <= vnaActualData[0][i].freq + 5e6))
			{
				ifound = i;
				break;
			}
		}
    }
	
    return (ifound);
}


int readLoadsActualData()
{
	
	FILE 		*fil;
	double 		freq;
	float		openReal, openImag,shortReal,shortImag,loadReal,loadImag;
	char 		*fname = "QBoxRLLoads.txt";
	char 		inLine[81];
	char		buffer[512];;
	unsigned int	numFreqs;
 	
	if((fil = fopen(tester->GetSysPath(fname,buffer),"r")) == NULL)
	{
		vnaActualData[0][0].freq = 837.52e6;
		vnaActualData[0][0].data.real = 0.947;
		vnaActualData[0][0].data.imag = -0.332;
		vnaActualData[1][0].freq = 837.52e6;
		vnaActualData[1][0].data.real = -0.943;
		vnaActualData[1][0].data.imag = 0.334;
		vnaActualData[2][0].freq = 837.52e6;
		vnaActualData[2][0].data.real = 0.0;
		vnaActualData[2][0].data.imag = 0.0;

		vnaActualData[0][1].freq = 1876.0e6;
		vnaActualData[0][1].data.real = 0.736;
		vnaActualData[0][1].data.imag = -0.682;
		vnaActualData[1][1].freq = 1876.0e6;
		vnaActualData[1][1].data.real = -0.727;
		vnaActualData[1][1].data.imag = 0.6855;
		vnaActualData[2][1].freq = 1876.0e6;
		vnaActualData[2][1].data.real = 0.0;
		vnaActualData[2][1].data.imag = 0.0;
		return 2;
	}
	numFreqs = 0;
	while(fgets(inLine,80,fil))
	{
		if(sscanf(inLine,"%lf %f %f &f &f &f &f",&freq,&openReal,&openImag,&shortReal,&shortImag,&loadReal,&loadImag) != 7)
		{	
				continue;
		}

		vnaActualData[0][numFreqs].freq = freq;
		vnaActualData[0][numFreqs].data.real = openReal;
		vnaActualData[0][numFreqs].data.imag = openImag;
		vnaActualData[1][numFreqs].freq = freq;
		vnaActualData[1][numFreqs].data.real = shortReal;
		vnaActualData[1][numFreqs].data.imag = shortImag;
		vnaActualData[2][numFreqs].freq = freq;
		vnaActualData[2][numFreqs].data.real = loadReal;
		vnaActualData[2][numFreqs].data.imag = loadImag;
		numFreqs++;

	}
	fclose(fil);
	
	return numFreqs;
}
