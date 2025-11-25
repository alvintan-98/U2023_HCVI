

BOOL AcArrayTestFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, unsigned int N, double dds_fr_freq,
					  const doubleArray& inFreq, char *fileName)
{
	//double inArr[5];
	BOOL testFailed	= FALSE;
    int size = sizeof(inFreq)/sizeof(inFreq[0]);      
    N = (64 * 1024);
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;

	
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    //double dds_fr_freq = 0.0 ;
	int k = 0;

	int PBIndex	 = 0;
	int startIndex = 0;
	float ripple = 0.0;
	float threedBFreq = 0.0;

    /*
	float * peakArray	= new float[4];

	float** freqArray	= new float*[4];
	float** magArray	= new float*[4]; 
	float** tempArray	= new float*[4];

	for ( int i=0;i<=3;i++ ) 
	{
		freqArray[i]	= new float[size];
		magArray[i]		= new float[size]; 
		tempArray[i]	= new float[size];

	}
*/

	FILE *fileHandle = openSaveFile(fileName);
	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_DMA_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return testFailed;
	}

    // Select sampling clock:
	if (1) {
	 	dds_fr_freq = 65.536 MHz; // FR DDS sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, dds_fr_freq);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);
	} 
	else
	{
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;
	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,0.0);
    dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	
	float voltP = 0.0;
	float voltM = 0.0;
	DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	// Set capture memory start address:
	unsigned int StartAdr = 0x0000;
    //source two tone fron SMIQ generator
    int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 4 dBm;
	double inputFreq   = 10 MHz;
	SmeSetOutput (gpibGen1, inputFreq, level1); //turn on generator for stablize
	SmeGateOn  (gpibGen1);
	tester->WaitmSec(10);  
	
	int index = 0;
	for(index = 0; index<=3 ; index++)
	{
		//stopFreq = pbFreq[index];
		filter = FILTER_MAP[index];
		fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]);
		fprintf(fileHandle,"Index\tFreq1(MHz)\tFundMag(dBm)\tNormFundMag(dBm)\n");
		dighsb->Connect(slot,chan,connect,range,filter);
		tester->WaitmSec(10);
		//int m = 0;
		for(k = 0; k< size; k++)
		{
			inputFreq = inFreq[k];
			SmeSetOutput (gpibGen1, inputFreq, level1);
			SmeGateOn  (gpibGen1);
			tester->WaitmSec(15);  
				// Start collecting ADC samples (immediate PC trigger mode):
				dighsb->Start(slot, chan, StartAdr, (N+1), DIGHSB_TRIGGER_CPU, FALSE);
				tester->WaitmSec(10);			// Read out samples from memory:
				unsigned int Adr = StartAdr;

				if(chan == 2)
				{
					dighsb->ReadWaveform(slot, chan, StartAdr, N, NULL, fArray);
				}
				else
				{
					dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray, NULL);
				}
		
			// Compute Mag FFT of the data:
			//bool avgPwr = false;
			//float *MagTemp  = new float[N/2];
			//bool vrms = true;
			//Pwrfft (N, avgPwr, fArray ,MagTemp); //get powerspectrum
			float *MagTemp1		= new float[N/2];
			LogdBm(N,50, fArray ,MagTemp1);  //add for debug
			delete [] MagTemp1;

			float outTHD_dB   = 0.0;
			float outSINAD_dB = 0.0; 
			float outSNHR_dB  = 0.0; 
			float outSFDR_dB  = 0.0;
			bool  dataSave	  = true;
		
			int M  = CalculateBin(N, dds_fr_freq, &inputFreq);
			float *pwrSpec = new float[N/2];
			AC(N, M, fArray, dds_fr_freq, inputFreq, 
					outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, pwrSpec,
					dataSave,	fileName);
			tester->WaitmSec(10);
			delete [] pwrSpec;
			
			fprintf(fileHandle,"%6d\t%10.5f\t%6.3f\t%6.3f\t%6.3f\t%6.3f\n",k,(inputFreq/1e6), 
								outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB);			

			str.Format("%s%s%s%s%10.6f%s", chStr, "THD of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outTHD_dB, -100, -50, U_dB);
			str.Format("%s%s%s%s%10.6f%s", chStr, "SINAD of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outSINAD_dB, 50, 100, U_dB);
			str.Format("%s%s%s%s%10.6f%s", chStr, "SNHR of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outSNHR_dB, 50, 100, U_dB);
			str.Format("%s%s%s%s%10.6f%s", chStr, "SFDR of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outSFDR_dB, 50, 100, U_dBc);
		}
		
	}
	fclose(fileHandle);
	
/*	delete [] peakArray;
	for ( int i = 0;i<=3;i++ ) 
	{
		delete [] freqArray[i];
		delete [] magArray[i];
		delete [] tempArray[i];
		
	}
		delete [] freqArray;
		delete [] magArray ;
		delete [] tempArray;
*/		
		
 return testFailed;
}