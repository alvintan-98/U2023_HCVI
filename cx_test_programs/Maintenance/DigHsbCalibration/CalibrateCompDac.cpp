// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
//#include "mathConstants.h" //add for debug noise issue
#include "DigHsbCalibration.h"
#include "CalibrateCompDac.h"
#include "DigHsb/DigHsbIDriver.h"
#include <math.h>
#include <string.h> 
#include <stdlib.h>
#include <stdio.h>

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//#define NOISE_DEBUG

#ifdef NOISE_DEBUG
ofstream oFile;
#endif

extern "C" TESTAPP_API CCV_STATE CalibrateCompDac() 
{
  // The purpose of this procedure is to determine the Comp DAC setting that yields the minimum
  // measured offset at the main ADC.
  //
  BOOL passFlag = TRUE;
  if ( !g_initPassed) {
	  return CCV_NOT_RUN;
  }
  tester->DLogTestTitle("DIGHSB Calibrate Comp DAC"); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07

	int slot = g_slot;
	int chan;
  StiDigHsbBoard* board = (StiDigHsbBoard*) dighsb->GetBoard(slot);
  StiDigHsbCalibration *calibration = board->GetCalibration();

  char comment[512];

  DIGHSB_CONN_TYPE connect;
  DIGHSB_RANGE range;
  DIGHSB_FILTER filter;

  for (int chanIndex = 0; chanIndex < DIGHSB_CHANS_PER_BOARD; chanIndex++) {
    chan = chanIndex+1;
    //connect internal offset source to GND
	  float offsetDacVal = 0.0;
	  DigHsbSetOffsetReference(slot,chan, DIGHSB_OFFSET_GND, offsetDacVal);

    for (int connectIndex = 0 ; connectIndex < NUM_CONNECT_TYPES; connectIndex++) {
      connect = DIGHSB_CONN_TYPE_MAP[connectIndex];

  		for (int rangeIndex = 0; rangeIndex < NUM_RANGES; rangeIndex++) {
        range = DIGHSB_RANGE_MAP[rangeIndex];

#ifdef NOISE_DEBUG
        char fileName[] = "dbgFile";
        char outputFilename[24];
        sprintf(outputFilename, "%s_Ch%d_con%s_rng%s.txt",   fileName, chan,
                DIGHSB_CONNECT_TYPE_STRING[connectIndex],  DIGHSB_RANGE_STRING[rangeIndex]);

        oFile.open(outputFilename, ios::out);
        if(!oFile){
          tester->DLogTestMessage(1,"Cannot open file <dbgFile_chx.txt> for writing");
          return CCV_FAILED;
        }
#endif

	  		for (int filterIndex = 0; filterIndex < NUM_FILTERS; filterIndex++) {     		  		
			  	filter = DIGHSB_FILTER_MAP[filterIndex];
				  
  				dighsb->Connect(slot,chan,connect,range,filter);
	  			DigHsbConnectDUTToGnd(slot, chan, connect);
		  		WaitWithSlotWrite(5000, slot);

          //int zeroOffsetTry = 0;
          unsigned int zeroOffsetCode;
		  float measureOffset = 0;         
          
          //while ( (fabs(measureOffset) > OFFSET_HI_LIMIT) && (zeroOffsetTry < 5) )
          //{
            zeroOffsetCode = NullifyCompDacOffset(slot, chan, connect);
            //measureOffset = 100 * DigHsbReadADC(slot,chan);
			float offset[NUM_AVGS];
			for (int measureInt = 0 ; measureInt < NUM_AVGS; measureInt++) 
			{ 
				offset[measureInt] = DigHsbReadADC(slot,chan) * 100;
				measureOffset += offset[measureInt];
				WaitWithSlotWrite(1, slot);
			}
			measureOffset /= NUM_AVGS;

			if (fabs(measureOffset) > 0.15)
				WaitWithSlotWrite(1, slot);		//breakpoint here

            //zeroOffsetTry++;
          //}

          //Measure noise can occasionally cause the binary search algorithm to make a wrong choice
          //a couple of bits before the LSB, resulting in a non-optimal offset code.  For this reason
          //the binary search is given 5 trys to come up with a code that produces an offset 
          //of <1% of range.
          calibration -> SetCompDacSetting(chan, connectIndex, rangeIndex, filterIndex, DIGHSB_COMPDAC_P, zeroOffsetCode);
          calibration -> SetCompDacSetting(chan, connectIndex, rangeIndex, filterIndex, DIGHSB_COMPDAC_M, (zeroOffsetCode ^ 0xFFFF) );

          //char msgTmp[512];
          //sprintf(msgTmp, "DIGHSB_COMPDAC_P : 0x%X, %d", zeroOffsetCode , zeroOffsetCode );
          //tester->DLogTestMessage(1, msgTmp);

          //Channel X, SE+/SE-/DIFF, range, filter
          sprintf(comment,"Connect Type: %s, Range: %s, Filter: %s", DIGHSB_CONNECT_TYPE_STRING[connectIndex], DIGHSB_RANGE_STRING[rangeIndex], DIGHSB_FILTER_STRING[filterIndex]); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
		  passFlag &= tester->DLog(DIGHSBCAL_AUTONUM, "Comp DAC Offset", measureOffset, OFFSET_LO_LIMIT, OFFSET_HI_LIMIT,U_PERCENT, comment, slot, chan); // Datalog update for OSI, SPR 117198, Chuck Brooks, 11/07/07
 
	  			WaitWithSlotWrite(1000, slot);		
		  	}//filterIndex
#ifdef NOISE_DEBUG
      oFile.close();
#endif
		  }//rangeIndex
	  }//connectIndex
  }//chanIndex

	g_passFlag &= passFlag;
	dighsb->BoardInit(g_slot);
	WaitWithSlotWrite(100000, slot);
	return passFlag ? CCV_PASSED : CCV_FAILED;

}//CalibrateCompDac() 

//---------------------------------------------------------------------------

#ifdef NOISE_DEBUG
void LogdBm (int inPoints, float *timeArray ,float *dBmArray)
{
	float	*tempInArray;
	float   *tempArray;
	float	scaleFactor;
	float	refPwr = 0.224;  // 0dBm = 0.224Vrms
	int		i;

	tempInArray = new float[inPoints];
	for (i = 0; i < inPoints; i++)
		tempInArray[i] = timeArray[i];
	tempArray = new float[inPoints];

	// perform real fft here
	scaleFactor = 2.0f/(float)inPoints;
	mathLib.Rfft (tempInArray, tempArray, inPoints);
	for (i=0; i<inPoints/2; i++)
	{
		dBmArray[i] = float(sqrt(double(tempArray[2*i]*tempArray[2*i] + tempArray[2*i+1]*tempArray[2*i+1])));
		dBmArray[i] *= scaleFactor;
		dBmArray[i] = 20.0*log10(dBmArray[i]/refPwr);
	}
	delete [] tempArray;
	delete [] tempInArray;
}
#endif

unsigned int NullifyCompDacOffset(int slot, int chan, DIGHSB_CONN_TYPE connect)
{
  //binary search algorithm to null offset error using comp dac
	const int NUM_BITS_COMP = 16;
	unsigned int bottom = 0;
	unsigned int top = (unsigned int) pow((double)2, NUM_BITS_COMP);
  unsigned int middle;

	for (int searchStep = 0; searchStep < NUM_BITS_COMP; searchStep++) {
	  middle = (top + bottom) / 2;
  	DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_P, middle);
	WaitWithSlotWrite(1000, slot);
	DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_M, (middle ^ 0xFFFF));
    int waitTime = 2+(16-searchStep);
		WaitWithSlotWrite(waitTime*1000, slot);
					
		//averaged measure offset		
  	float offset[NUM_AVGS];
  	  float offsetAvg = 0.0;
   
		for (int measureInt = 0 ; measureInt < NUM_AVGS; measureInt++) {
			offset[measureInt] = DigHsbReadADC(slot,chan) * 100;
			offsetAvg += offset[measureInt];
		  WaitWithSlotWrite(1, slot);
  	}     
	  offsetAvg /= NUM_AVGS;
    
#ifdef NOISE_DEBUG
    //  //02_23_06 Add to debug noise issue 
    // DIGHSB_RANGE range    = DIGHSB_RANGE_2_5V;
    // DIGHSB_FILTER filter  = DIGHSB_FILTER_BYPASS;

    DigHsbConnectDUTToGnd(slot, chan, connect);
    dighsb->Connect(slot,chan,DIGHSB_CONN_DUT_SE_P_A,DIGHSB_RANGE_75MV,DIGHSB_FILTER_BYPASS);
    double sampleFreq = 65.536 * 1.0e6;
    dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
    int N = 64*1024;
    float fArray[64*1024];
    dighsb->DefineWaveform(slot,chan,"Wave", 0,  N);
    dighsb->Start(slot, chan, "Wave", false);
		WaitWithSlotWrite(200000, slot);
    if(chan == 2)
      dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray, N, 0);
    else
      dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL, N, 0);   
    float *MagTemp  = new float[N/2];
		LogdBm(N, fArray ,MagTemp);
 
   for (int ii=0; ii<(N/2); ii++)
      oFile<<" "<< MagTemp[ii] << endl;

    delete(MagTemp);

   //End of Adding====================
#endif

    if (offsetAvg > 0.0) {
		  top = middle;
		} else if (offsetAvg < 0.0) {
		 	bottom = middle;
		}
		 WaitWithSlotWrite(1, slot);
  }
  return middle;
}//NullifyCompDacOffset
