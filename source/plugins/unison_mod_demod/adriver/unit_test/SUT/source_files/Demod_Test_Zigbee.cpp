# include "Demod_Test_Zigbee.h"

StringS getWaveformZigbee(ZIGBEEWAVE ZigbeeWave, StringS &waveformName)
{
	waveformName	= "";
	switch(ZigbeeWave)
	{
		case (ZigBeeOqpsk_16MFS_8192samp) : 								{ waveformName = "ZigBeeOqpsk_16MFS_8192samp.urf";					break; }
    case (ZigBeeOqpsk_16MFS_8192samp_burstDC50) : 								{ waveformName = "ZigBeeOqpsk_16MFS_8192samp_burstDC50.bin";					break; }
        
  }    
	StringS		waveformPath		("./waveforms/" + waveformName);
					waveformName	= ZigbeeWave.GetEnumName()+CONV.FloatToString(ZigbeeWave.GetScalarValue());
                   
	return waveformPath;

}

TMResultM TestZigbee(ZIGBEEWAVE waveForTest, IntS testNo)
{
    TMResultM    localTMResult(TM_NOTEST);
    FloatM       measureEvm;
    IntS         tnum(testNo);
        
    TIME.StopTimer(); // RG:
    
    
    ZigbeeTest waveUnderTest;
    waveUnderTest.prepareTimeDomainWaveData(waveForTest);
    
    measureEvm = waveUnderTest.zigbeeEvm(ZIGBEE_FREQ_CORR_OFF);
    ++tnum;  DLOGMOD.ValueLS(measureEvm, tnum, localTMResult);

 
    waveUnderTest.addNoise(.004, 42);
    measureEvm = waveUnderTest.zigbeeEvm(ZIGBEE_FREQ_CORR_OFF);
    ++tnum;  DLOGMOD.ValueLS(measureEvm, tnum, localTMResult);
 
 
    waveUnderTest.addPhaseError(1e3);
    measureEvm = waveUnderTest.zigbeeEvm(ZIGBEE_FREQ_CORR_ON);
    ++tnum;  DLOGMOD.ValueLS(measureEvm, tnum, localTMResult);

   return localTMResult;
    
}

void ZigbeeTest::prepareTimeDomainWaveData                (ZIGBEEWAVE ZigbeeWave)
{
    FloatM1D     TimeDomainWaveform;
    StringS      waveForLoad;
    StringS      fullPath;
    
    fullPath = getWaveformZigbee                 (ZigBeeOqpsk_16MFS_8192samp, waveForLoad);
    myWaveform.LoadFromFile                     (waveForLoad, fullPath);
    
    if(ZigbeeWave == 1)
    {   
        FloatS1D loadedArray;
        StringS  loopbackPath = getWaveformZigbee(ZigbeeWave, waveForLoad);
        VSA.Math.GetFloatArray(loopbackPath, loadedArray);
        TimeDomainWaveform = loadedArray;
    }
    else
    {
    VSA.Math.InterleaveComplex(myWaveform.iArray, myWaveform.qArray, TimeDomainWaveform);
    }
    BBTimeDomainWaveform =                      TimeDomainWaveform;
    MeasuredTimeDomainWaveform =                BBTimeDomainWaveform;
}



FloatM ZigbeeTest::zigbeeEvm(ZigBeeFreqCorrectionS correction)
{

ZigbeeDemodOptions opts;
opts.FrequencyCorrection = correction;

VSAPlotter::PLOT.BasicLine("ZigbeeTimeDomain", "TD", "mtd", MeasuredTimeDomainWaveform);

// TIME.StartTimer(); // RG:
  //  VSA.ZIGBEE.EvmV2(MeasuredTimeDomainWaveform, 0.0, myWaveform.bbSampleRate, opts, results, true);
   VSA.ZIGBEE.Evm(MeasuredTimeDomainWaveform, 0.0, myWaveform.bbSampleRate, correction, results, false);
// FloatS TT = TIME.StopTimer(); // RG:
// std::cout << "ZigbeeTest::zigbeeEvm Time = " << TT << std::endl; // RG:
    return results.evm;
}

void ZigbeeTest::addPhaseError(FloatS phaseShift)
{    
    MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
    VSA.Math.FrequencyCorrect(MeasuredTimeDomainWaveform, myWaveform.bbSampleRate, phaseShift);
}

void createZigbeeBurst()
{
    ZigbeeWaveformData burstData;
    burstData.LoadFromFile("burst", "/u/lzakrajs/Projects/MergedModSQAu1709/Libraries/Demod_Test_Zigbee/waveforms/ZigBeeOqpsk_16MFS_8192samp.urf");
    FloatM1D TimeDomainWaveformM;
    VSA.Math.InterleaveComplex(burstData.iArray, burstData.qArray, TimeDomainWaveformM);
    FloatS1D TimeDomainWaveform = TimeDomainWaveformM[SITE_1];
    IntS size = TimeDomainWaveform.GetSize();
    TimeDomainWaveform.Resize(size*2);
    VSA.Math.TimeDelay(TimeDomainWaveform, burstData.bbSampleRate, size/(2*burstData.bbSampleRate));
    TimeDomainWaveformM = TimeDomainWaveform;
    ZigbeeEvmData results;
    VSA.Math.WriteFloatArray("/u/lzakrajs/Projects/MergedModSQAu1709/Libraries/Demod_Test_Zigbee/waveforms/ZigBeeOqpsk_16MFS_8192samp_burstDC50.bin", TimeDomainWaveform);
    VSA.ZIGBEE.Evm(TimeDomainWaveformM, 0.0, burstData.bbSampleRate, ZIGBEE_FREQ_CORR_OFF, results, true);
    VSAPlotter::PLOT.BasicLine("Basic", "Zigburst", "tag", TimeDomainWaveformM);
}
