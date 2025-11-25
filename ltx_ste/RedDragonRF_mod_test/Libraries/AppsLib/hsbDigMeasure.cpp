#include <UnisonDiag.h>
#include <UnisonBIFs.h>
#include "IDriver.h"
#include "RF32.h"
#include "DigHsbIDriver.h"
//#include "mathConstants.h"
#include "DiagCommonSupport.h"
#include <iostream>
#include <iomanip>
using namespace std;

static 	GNUPlotSV			HSBDIG_TimePlot("timeDomaindata", "IF Capture Time Domain");
static 	IntS				HSBDIG_TimePlotIndex = 0;

static 	GNUPlotSV			HSBDIG_FreqPlot("freqDomaindata", "IF Capture Freq Domain");
static 	IntS				HSBDIG_FreqPlotIndex = 0;


int CalculateBin (int N, double Fs, double *Ftone)	/*	Number of Samples, Sampling Frequency (kHz), Desired Tone Frequency (kHz) */
{
	int    M;										/*	Output Bin Number */
	double Mtemp, M_local;
	int    NyqRegion = 1;							/*	0< Region1 <F2/2 ,  Fs/2<Region2<1Fs; 
														Fs< Region3 <3F2/2, 3Fs/2<Region4<2Fs; 
														2Fs< Region5 <5F2/2, 5Fs/2<Region6<3Fs; 
														3Fs< Region7 <7F2/2, 7Fs/2<Region8<4Fs; */

	
	M_local =  (*Ftone *(double)(N))/Fs;			/*	calculate fractional M: */
	M  =  (int)(M_local + 0.5);						/*	round to get an integer value for M: */
	Mtemp = M;

	*Ftone = ((double) (M)) * Fs / ((double) N);	/*	calculate actual bin tone */
	while (Mtemp > (N/2))
	{
		Mtemp = N - Mtemp;
		NyqRegion = NyqRegion + 1;
		if (Mtemp<0)
		{
			Mtemp = (Mtemp * (-1));
		}
	}           
	M = (int)Mtemp;
	return M;
}


float hsbDigMeasure(double *toneFreq)

{
	int digSlot = 12; 
	int digChan = 1; 
	double sampleFreq = 0.0 ;
	unsigned int startAddr = 0;  
	bool startTrigger = false;
	bool checkTimeout = true;
	bool trueorFalse;
	int num_elements;
	float toneMag =0.0 ;

  DigHsbBoardInit(digSlot,true);

	sampleFreq = 65.536e6; // msb_freqs.txt
	DigHsbSetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
	int digM; //0000; //= awgM;
	unsigned int digNtemp    = (unsigned int)(64*1024); //(unsigned int) (105.0e3); //(unsigned int)(64*1024);
	unsigned int offSetPoint = (unsigned int)(((unsigned int)(65.536e6/digNtemp)) * 3.0);
	unsigned int digN		    = digNtemp ;//+ offSetPoint; 
 
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V; 
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_DIFF_A;//DIGHSB_CONN_DUT_SE_P_A; //DIGHSB_CONN_COAX_USER;////DIGHSB_CONN_COAX_SYS; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;  ////DIGRF32.WW20100707DHSB_FILTER_40MHZ;//DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	DigHsbSetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_DAC, 0.0);//DIGHSB_OFFSET_GND,0.0);
	DigHsbConnect(digSlot,digChan,connect,range,filter,false);
	StiIDriver::WaitmSec(50);
	DigHsbDefineWaveform(digSlot, digChan, "Wave",startAddr, digN, 1, false);

       
	float *fArray = new float[digN]; 
	float *fArray2 = new float[digN]; 
                
                
	TIME.Wait(1msec);
                
	DigHsbStart(digSlot, digChan, "Wave",startTrigger, false, 1);
		
	float tOut = 100.0e-3; //50ms
	tOut = ((float)digN/sampleFreq) * 1000;
	checkTimeout = DigHsbWait(digSlot, digChan, tOut);
	TIME.Wait(1msec);

	DigHsbReadWaveform(digSlot, digChan, "Wave",fArray, fArray2, 0, 0, false);

	float *MagTemp  = new float[digN/2];  
        
	LogdBm(digN, 50, fArray,  MagTemp);
                 
	digM = CalculateBin(digN, sampleFreq,&toneFreq[0]);

	//cout<< " M =  "<<digM<< "\t"<<endl;
	toneMag = MagTemp[digM];  // get value of tone in dBm

	delete [] fArray;
	delete [] fArray2;
	delete [] MagTemp;

    if (toneMag > 7.0)
    {
        cout << " ****WARNING POSSIBLE HSBDIG OVERRANGE***" << endl;
        cout << "Measured Tone = " << toneMag << "dBm" << endl;
    }
                
	return toneMag;               
}

FloatS hsbDigMeasure_NoisePower(BoolS HSBDIG_PlotTime, BoolS HSBDIG_PlotFreq)

{
	int digSlot = 12; 
	int digChan = 1; 
	double sampleFreq = 0.0 ;
	unsigned int startAddr = 0; 
	bool startTrigger = false;
	bool checkTimeout = true;
	bool trueorFalse;
	int num_elements;
	float toneMag =0.0 ;

	sampleFreq = 4.096e6; 
	DigHsbSetSampleRate(digSlot, DIGHSB_CLKSEL_DDS, sampleFreq);
	//DigHsbSetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq * 64);
	
	int digM; //0000; //= awgM;
	unsigned int digNtemp    = (unsigned int)(1024); //(unsigned int) (105.0e3); //(unsigned int)(64*1024);
	//unsigned int offSetPoint = (unsigned int)(((unsigned int)(65.536e6/digNtemp)) * 3.0);
	unsigned int digN		    = digNtemp ;//+ offSetPoint; 
	
	//DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V; 
	//DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_DIFF_A;//DIGHSB_CONN_DUT_SE_P_A; //DIGHSB_CONN_COAX_USER;////DIGHSB_CONN_COAX_SYS; //
	//DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;  ////DIGRF32.WW20100707DHSB_FILTER_40MHZ;//DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	//DigHsbSetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_DAC, 0.0);//DIGHSB_OFFSET_GND,0.0);
	//DigHsbConnect(digSlot,digChan,connect,range,filter,false);
	//StiIDriver::WaitmSec(50);
	
	DigHsbDefineWaveform(digSlot, digChan, "Wave",startAddr, digN, 1, false);

       
	float *fArray = new float[digN]; 
	float *fArray2 = new float[digN]; 
                
                
	TIME.Wait(1msec);
                
	DigHsbStart(digSlot, digChan, "Wave",startTrigger, false, 1);

	float tOut = 100.0e-3; //50ms
	tOut = ((float)digN/sampleFreq) * 1000;
	checkTimeout = DigHsbWait(digSlot, digChan, tOut);
	TIME.Wait(1msec);

	DigHsbReadWaveform(digSlot, digChan, "Wave",fArray, fArray2, 0, 0, false);

	FloatS1D TimeDomainData(digN,0.0);
	for (UnsignedS i = 0; i < digN; ++i)
	{
        TimeDomainData[i] = FloatS(fArray[i]);
	}
	/*
            __Name = RF32MeasSettings;
            UseAutocal = __Expression { __String = "false"; }
            UseDDC = __Expression { __String = "false"; }
            numUtps = __Expression { __String = "1"; }
            digSampleRate = __Expression { __String = "1.024e6"; }
            IFfreq = __Expression { __String = "1.101e6"; }
            CaptureSize = __Expression { __String = "1024"; }
            PlotFreq = __Expression { __String = "true"; }
            PlotTime = __Expression { __String = "true"; }
*/
/*
	TIME.Wait(500msec);
	
	RF.StartMeasure(mpins);

	FloatM1D TimeDomainDataM(HSBDIG_N);
	FloatM1D	dArray2SV(HSBDIG_N);
	FloatS1D TimeDomainData;
//	RF.ReadTimeDomain (mpins[0], TimeDomainDataM);
	RF.ReadTimeDomain (mpins[0], TimeDomainDataM, dArray2SV);
	TimeDomainData = TimeDomainDataM[SITE_1];
	
*/	
	FloatS 	MeasBW = 600e6;   // Approx Bandwidth of 1MHz BPF
	
	FloatS TotalNoisePower = MATH.Pow(MATH.RMS(TimeDomainData),2) / 50.0;
	FloatS NoisePower_WperHz = TotalNoisePower / MeasBW;
	
	if(HSBDIG_PlotTime)  
	{
		HSBDIG_TimePlot.SetPersist(true);
		HSBDIG_TimePlotIndex = HSBDIG_TimePlot.PlotTimeDomain(HSBDIG_TimePlotIndex, TimeDomainData, sampleFreq);   
	}
	
	if(HSBDIG_PlotFreq)
	{
		HSBDIG_FreqPlot.SetPersist(true);
		HSBDIG_FreqPlotIndex = HSBDIG_FreqPlot.PlotdBm(HSBDIG_FreqPlotIndex, TimeDomainData, sampleFreq);   
	}
	
	return NoisePower_WperHz;

}

