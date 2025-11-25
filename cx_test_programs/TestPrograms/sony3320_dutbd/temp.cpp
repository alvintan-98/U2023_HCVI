/*	// measure with Digitizer
	dig->Start       (6, DIG_DUAL_CHAN, 0, 4096, DIG_TRIGGER_CPU);
	dig->ReadWaveform(6, DIG_DUAL_CHAN, 0, 4096, iArray, qArray);
//	dig->Disconnect  (6, DIG_DUAL_CHAN);

	// I
	stiRfft (iArray, fftArray, MAXSAMPLES);
	magnitude = getMagnitudeBin1kHz( fftArray, 67, MAXSAMPLES );
	result[1] = maxGainI = 10.0 * log10(20.0 * magnitude * magnitude) - ifLvl;
	testExec->DLog(301, "Max Gain I", result[1], minLimit[1], maxLimit[1], U_dB);

	// Q
	stiRfft (qArray, fftArray, MAXSAMPLES);
	magnitude = getMagnitudeBin1kHz( fftArray, 67, MAXSAMPLES );
	result[3] = maxGainQ = 10.0 * log10(20.0 * magnitude * magnitude) - ifLvl;
	testExec->DLog(309, "Max Gain Q", result[3], minLimit[3], maxLimit[3], U_dB);
*/

/* 
	rf->DigStart(DIG_DUALCHAN);
	rf->DigReadArray(DIG_DUALCHAN, iArray, qArray);
//	rf->DigDisconnect(DIG_CHAN1);
//	rf->DigDisconnect(DIG_CHAN2);

	// I
	stiRfft (iArray, fftArray, MAXSAMPLES);
	magnitude = getMagnitudeBin1kHz( fftArray, 67, MAXSAMPLES );
	result[2] = minGainI = 10.0 * (float)log10(20.0 * magnitude * magnitude) - (-20 dBm);
	testExec->DLog(302, "Min Gain I", result[2], minLimit[2], maxLimit[2], U_dB);

	// Q
	stiRfft (qArray, fftArray, MAXSAMPLES);
	magnitude = getMagnitudeBin1kHz( fftArray, 67, MAXSAMPLES );
	result[4] = minGainQ = 10.0 * (float)log10(20.0 * magnitude * magnitude) - (-20 dBm);
	testExec->DLog(310, "Min Gain Q", result[4], minLimit[4], maxLimit[4], U_dB);

*/

	// Measure with RFx Digitizer.   
	rf->DigConnect(DIG_CHAN1,    1 V, DIG_NOFILTER, DIG_LOCALGS, 4.096 MHz);
	rf->DigConnect(DIG_CHAN2,    1 V, DIG_NOFILTER, DIG_LOCALGS, 4.096 MHz);
	Sleep(10);

	setupDig(DIG_DUAL_CHAN, 4.096 MHz, DIG_RANGE_4V);
	dig->Connect(6, DIG_DUAL_CHAN, DIG_CONNECTION_DIFF, DIG_NO_FILTER, DIG_RANGE_1V ,DIG_AC_COUPLED,DIG_IMPED_HIGH);

	Sleep(5);

//	rf->DigMeasureSetup(DIG_FREQ, 67, 4096, DIG_INT_TRIG);
//	Sleep(10);
	rf->DigStart(DIG_DUALCHAN);
	rf->DigReadArray(DIG_DUALCHAN, iArray, qArray);

	// I
	result[1] = maxGainI = 20.0 * (float)log10(iArray[67] / DBM0) - ifLvl;
	testExec->DLog(301, "Max Gain I", result[1], minLimit[1], maxLimit[1], U_dB);

	// Q
	result[3] = maxGainQ = 20.0 * (float)log10(qArray[67] / DBM0) - ifLvl;
	testExec->DLog(309, "Max Gain Q", result[3], minLimit[3], maxLimit[3], U_dB);


	// Measure with RFx Digitizer.   
//	setupDig(DIG_DUAL_CHAN, 4.096 MHz, DIG_RANGE_4V);
//	dig->Connect(6, DIG_DUAL_CHAN, DIG_CONNECTION_DIFF, DIG_NO_FILTER, DIG_RANGE_1V ,DIG_AC_COUPLED,DIG_IMPED_HIGH);
//	Sleep(15);

	dig->Start       (6, DIG_DUAL_CHAN, 0, 4096, DIG_TRIGGER_CPU);
	dig->ReadWaveform(6, DIG_DUAL_CHAN, 0, 4096, iArray, qArray);
	// I
	stiRfft (iArray, fftArray, MAXSAMPLES);
	magnitude = getMagnitudeBin1kHz( fftArray, 100, MAXSAMPLES );
	result[10] = 20.0 * (float)log10(magnitude / DBM0) - ifLvl;
	result[10] -= maxGainI; 
	testExec->DLog(324, "Filter I 100kHz", result[10], minLimit[10], maxLimit[10], U_dB);
	
	// Q
	stiRfft (qArray, fftArray, MAXSAMPLES);
	magnitude = getMagnitudeBin1kHz( fftArray, 100, MAXSAMPLES );
	result[12] = 20.0 * (float)log10(magnitude / DBM0) - ifLvl;
	result[12] -= maxGainQ; 
	testExec->DLog(327, "Filter Q 100kHz", result[12], minLimit[12], maxLimit[12], U_dB);



/*
	// Measure with RF Digitizer.   
//	rf->DigConnect(DIG_CHAN1, 50 mV, DIG_125KLPF, DIG_LOCALGS, 4.096 MHz);
	rf->DigConnect(DIG_CHAN1,100 mV, DIG_250KLPF, DIG_LOCALGS, 4.096 MHz);
	rf->DigMeasureSetup(DIG_FREQ, 67, 4096, DIG_INT_TRIG);
	Sleep(20);

	rf->DigStart(DIG_CHAN1);
	rf->DigReadArray(DIG_CHAN1, array, nullArray);
//	rf->DigDisconnect(DIG_CHAN1);
//	rf->DigDisconnect(DIG_CHAN2);

	result[5] = 20.0 * (float)log10(array[67] / DBM0) - (-20 dBm);
	result[5] -= (minGainI + 2 dBm);
*/


/*
	// Measure with Digitizer.   
//	setupDig(DIG_CHAN_1, 4.096 MHz, DIG_RANGE_1V);
//	dig->Connect     (6, 1, DIG_CONNECTION_DIFF, DIG_NO_FILTER, DIG_RANGE_1V ,DIG_AC_COUPLED,DIG_IMPED_HIGH);
	dig->Start       (6, DIG_DUAL_CHAN, 0, 4096, DIG_TRIGGER_CPU);
	Sleep(15);

	dig->Start       (6, 1, 0, 4096, DIG_TRIGGER_CPU);
	dig->ReadWaveform(6, 1, 0, 4096, array);
	// I
	stiRfft (array, fftArray, MAXSAMPLES);
	magnitude = getMagnitudeBin1kHz( fftArray, 67, MAXSAMPLES );
	result[5] = 20.0 * (float)log10(magnitude / DBM0) - (-20 dBm);
	result[5] -= (minGainI + 2 dBm);
*/