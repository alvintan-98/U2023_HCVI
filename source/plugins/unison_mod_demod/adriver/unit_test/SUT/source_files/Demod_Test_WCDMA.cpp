# include "Demod_Test_WCDMA.h"


TMResultM TestWCDMA(WCDMAWAVE waveForTest, IntS testNo)
{
    TMResultM    localTMResult(TM_NOTEST);
    FloatM       measureEvm;
    IntS         tnum(testNo);
        
    TIME.StopTimer(); // RG:
    
    WCDMATest waveUnderTest;
    waveUnderTest.prepareTimeDomainWaveData(waveForTest);
    
    measureEvm = waveUnderTest.wcdmaEvm();
    ++tnum;  DLOGMOD.ValueLS(measureEvm, tnum, localTMResult);
    
    waveUnderTest.addNoise(.004, 42);
    measureEvm = waveUnderTest.wcdmaEvm();
    ++tnum;  DLOGMOD.ValueLS(measureEvm, tnum, localTMResult);
return localTMResult;
   
    
}

void WCDMATest::prepareTimeDomainWaveData                (WCDMAWAVE wcdmaWave)
{
    FloatM1D     TimeDomainWaveform;
    StringS      waveForLoad;
    StringS      fullPath;
    
    fullPath = getWaveformWCDMA                 (wcdmaWave, waveForLoad);
    myWaveform.LoadFromFile                     (waveForLoad, fullPath);
    VSA.Math.ModulateOntoCarrier                (myWaveform.iArray,myWaveform.qArray, myWaveform.bbSampleRate, myWaveform.chipRate, TimeDomainWaveform);
    BBTimeDomainWaveform =                      TimeDomainWaveform;
    MeasuredTimeDomainWaveform =                BBTimeDomainWaveform;
}

StringS WCDMATest::getWaveformWCDMA(WCDMAWAVE wcdmaWave, StringS &waveformName)
{
	waveformName	= "";
	switch(wcdmaWave)
	{
		case (WCDMA_TC3_1SLOT_4xOsr) : 								{ waveformName = "WCDMA_TC3_1SLOT_4xOsr";					break; }
        
  }    
	StringS		waveformPath		("./waveforms/" + waveformName+".urf");
					waveformName	= wcdmaWave.GetEnumName()+CONV.FloatToString(wcdmaWave.GetScalarValue());
	return waveformPath;

}

FloatM WCDMATest::wcdmaEvm()
{
// TIME.StartTimer(); // RG:
    VSA.WCDMA.Evm(MeasuredTimeDomainWaveform, myWaveform, results, false);
// FloatS TT = TIME.StopTimer(); // RG:
// std::cout << "WCDMATest::wcdmaEvm Time = " << TT << std::endl; // RG:
    return results.evm;
}
