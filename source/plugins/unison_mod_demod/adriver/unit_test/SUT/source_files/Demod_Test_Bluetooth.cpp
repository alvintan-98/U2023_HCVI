# include "Demod_Test_Bluetooth.h"

const double timeoutBluetooth = (IsLongRunEnvBuild() ? (60 * 5) : 10); //seconds

void printBTwave(FloatM1D &wave)
{
    FloatS1D Wave = wave[SITE_1];
    VSAPlotter::PLOT.BasicLine("wavemeasured", "loopback", "tag", Wave);
}
StringS getWaveformBT(BTWAVE btWave, StringS &waveformName)
{
	waveformName	= "";
	switch(btWave)
    {
        case (BTLE_PDU0x0F_1slot_32xOSRSrc) : 								{ waveformName = "BTLE_PDU0x0F_1slot_32xOSRSrc.urf";					break; }
        case (BTLE_PDU0xAA_1slot_32xOSRSrc) : 								{ waveformName = "BTLE_PDU0xAA_1slot_32xOSRSrc.urf";					break; }
        case (BTLE_0F_cmplxBluetoothLeCapture20dB) : 								{ waveformName = "BTLE_0F_cmplxBluetoothLeCapture20dB.bin";					break; }
        case (BTLE_AA_cmplxBluetoothLeCapture20dB) : 								{ waveformName = "BTLE_AA_cmplxBluetoothLeCapture20dB.bin";					break; }
        case (BTEDR_TestWaveTemp  ) : 								              { waveformName = "BTEDR_TestWaveTemp.bin";					break; }
        
    }    
	StringS		waveformPath		("./waveforms/" + waveformName);
					waveformName	= btWave.GetEnumName()+CONV.FloatToString(btWave.GetScalarValue());
	return waveformPath;

}


TMResultM TestBluetooth(BTWAVE testWave, IntS testNo)
{
    TMResultM    localTMResult(TM_NOTEST);
    
    IntS         tnum(testNo);
    
    BluetoothTest myWaveform;
    BluetoothLeDemodResults btTestResults;
    myWaveform.prepareTimeDomainWaveData(testWave);
    
    TIME.StopTimer(); // RG:

  
     btTestResults = myWaveform.BTLeEvmTest();
     
     
     ++tnum; DLOGMOD.ValueLS(btTestResults.dFxAverage[0], tnum, localTMResult);     
     ++tnum; DLOGMOD.ValueLS(btTestResults.BurstDuration[0], tnum, localTMResult);
     ++tnum; DLOGMOD.ValueLS(btTestResults.BurstPeakPower[0], tnum, localTMResult);
     ++tnum; DLOGMOD.ValueLS(btTestResults.BurstPower[0], tnum, localTMResult);
     ++tnum; DLOGMOD.ValueLS(btTestResults.BurstStartIndices[0], tnum, localTMResult);
     ++tnum; DLOGMOD.ValueLS(btTestResults.F0[0], tnum, localTMResult);
     //++tnum; DLOGMOD.ValueLS(btTestResults.OversamplingRatio , tnum, localTMResult);
     ++tnum; DLOGMOD.ValueLS(btTestResults.PacketType[0], tnum, localTMResult);
     ++tnum; DLOGMOD.ValueLS(btTestResults.PduStartIndex[0], tnum, localTMResult);
     
     if (testWave == BTLE_PDU0xAA_1slot_32xOSRSrc || testWave == BTLE_AA_cmplxBluetoothLeCapture20dB)
     {
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetDeltaF2Average(), tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetDeltaF2Max99p9Pct(), tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetMaximumDriftFromF0() , tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetMaximumDriftRate() , tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetMaximumF1F0Delta() , tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetMaximumFn() , tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetMinimumDeltaF2Max() , tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetMinimumFn() , tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.MaxDriftFromPreamble[0], tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.MaxDriftPer50us[0], tnum, localTMResult);
     }
     else if (testWave == BTLE_PDU0x0F_1slot_32xOSRSrc || testWave == BTLE_0F_cmplxBluetoothLeCapture20dB)
     {
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetMaximumDeltaF1Max(), tnum, localTMResult);
        ++tnum; DLOGMOD.ValueLS(btTestResults.GetMinimumDeltaF1Max() , tnum, localTMResult);
     }
   
     
     
     /*
     std::cout << "dFxAverage:                     " << btTestResults.dFxAverage << std::endl;
     std::cout << "Burst Duration:                 " << btTestResults.BurstDuration << std::endl;
     std::cout << "Burst Peak Power:               " << btTestResults.BurstPeakPower << std::endl;
     std::cout << "Burst Power:                    " << btTestResults.BurstPower << std::endl;
     std::cout << "Burst Indices:                  " << btTestResults.BurstStartIndices << std::endl;
     std::cout << "Drift per 50us:                 " << btTestResults.DriftPer50us << std::endl;
     std::cout << "F0:                             " << btTestResults.F0 << std::endl;
     std::cout << "Fn:                             " << btTestResults.Fn << std::endl;
    
   
    std::cout << "Average Burst Power:            ";
    btTestResults.GetAverageBurstPower().Print();
    
    std::cout << "Delta F1 Average:               ";
    btTestResults.GetDeltaF1Average().Print();
    std::cout << "Delta F2 Average:               ";
    btTestResults.GetDeltaF2Average().Print();
    std::cout << "Delta F2 Maxx 99p9%:            ";
    btTestResults.GetDeltaF2Max99p9Pct().Print();
    std::cout << "F0 Average:                     ";
    btTestResults.GetF0Average().Print();
    std::cout << "Maximum Delta F1 Max:           ";
    btTestResults.GetMaximumDeltaF1Max().Print();
    std::cout << "Maximum Delta F2 Max:           ";
    btTestResults.GetMaximumDeltaF2Max().Print();
    std::cout << "Maximum Drift from F0:          ";
    btTestResults.GetMaximumDriftFromF0().Print();

    
    
    std::cout << "Max Drift Rate:                 ";
    btTestResults.GetMaximumDriftRate().Print();
    std::cout << "Max F1 F0 Delta:                ";
    btTestResults.GetMaximumF1F0Delta().Print();
    std::cout << "Max Fn:                         ";
    btTestResults.GetMaximumFn().Print();
    std::cout << "Minimum Delta F1:               ";
    btTestResults.GetMinimumDeltaF1Max().Print();
    std::cout << "Minimum Delta F2:               ";
    btTestResults.GetMinimumDeltaF2Max().Print();
    std::cout << "Minimum Fn:                     ";
    btTestResults.GetMinimumFn().Print();
    std::cout << "Number of Bursts Analyzed:      ";
    btTestResults.GetNumberOfBurstsAnalyzed().Print();
    std::cout << "Peak Burst Power:               ";
    btTestResults.GetPeakBurstPower().Print();
    
    std::cout << "Mixed Packet Analysis?          " << btTestResults.IsMixedPacketAnalysis() << std::endl;
    
    std::cout << "Drift from preamble:            " << btTestResults.MaxDriftFromPreamble << std::endl;
    std::cout << "Max drift per 50us:             " << btTestResults.MaxDriftPer50us << std::endl;
    std::cout << "Number of burst analyzed:       " << btTestResults.NumBurstsAnalyzed << std::endl;
    std::cout << "OSR:                            " << btTestResults.OversamplingRatio << std::endl;
    std::cout << "Packet Type:                    " << btTestResults.PacketType << std::endl;
    std::cout << "PDU start index:                " << btTestResults.PduStartIndex << std::endl;
    */
    return localTMResult;
}

BluetoothLeDemodResults BluetoothTest::BTLeEvmTest()
{   
    //VSA.Math.AppendCopy(MeasuredTimeDomainWaveform, 10);
    //printBTwave(MeasuredTimeDomainWaveform);
    //opts.numberOfBurstsToAnalyze = 5;
    VSA.BT.LeDemodulation(MeasuredTimeDomainWaveform, 32e6, results, opts, false);
    return results;
}


void BluetoothTest::prepareTimeDomainWaveData(BTWAVE btWave)
{
    
    StringS      waveForTest;
    StringS      fullPath;
    FloatS       delayTime;
    
    if (btWave == 2 )
    {
        fullPath = getWaveformBT                   (BTLE_PDU0x0F_1slot_32xOSRSrc, waveForTest);
    }
    else if (btWave == 3)
    {
        fullPath = getWaveformBT                   (BTLE_PDU0xAA_1slot_32xOSRSrc, waveForTest);
    }
    else
    {
        fullPath = getWaveformBT                   (btWave, waveForTest);
    }
    
    myBTWave.LoadFromFile                     (waveForTest, fullPath);
    
    
    VSA.Math.InterleaveComplex                  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);
    delayTime = (myBTWave.bbSamples/myBTWave.bbSampleRate)/2;
    VSA.Math.TimeDelay(BBTimeDomainWaveform, myBTWave.bbSampleRate, delayTime);
    MeasuredTimeDomainWaveform                  =  BBTimeDomainWaveform;
    if (btWave == 2 || btWave == 3)
    {   
        FloatS1D loadedArray;
        StringS  loopbackPath = getWaveformBT(btWave, waveForTest);
        VSA.Math.GetFloatArray(loopbackPath, loadedArray);
        BBTimeDomainWaveform = loadedArray;
        MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
    }
}

void BluetoothTest::addPhaseError(FloatS phaseShift)
{    
    MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
    VSA.Math.FrequencyCorrect(MeasuredTimeDomainWaveform, myBTWave.bbSampleRate, phaseShift);
}



TMResultM TestBluetoothEDR(BTWAVE testWave, IntS testNo)
{
    TMResultM    localTMResult(TM_NOTEST);
    
    IntS         tnum(testNo);
    
    BluetoothTest myWaveform;
    BluetoothEdrDemodResults btTestResults;
    myWaveform.prepareTimeDomainWaveDataEdr(testWave);
    

  
     btTestResults = myWaveform.BTEdrEvmTest();
     
     return localTMResult;
}

void BluetoothTest::prepareTimeDomainWaveDataEdr                (BTWAVE btWave)
{
        StringS      waveForTest;
        StringS      fullPath;
        FloatS1D loadedArray;
        StringS  loopbackPath = getWaveformBT(btWave, waveForTest);
        VSA.Math.GetFloatArray(loopbackPath, loadedArray);
        BBTimeDomainWaveform = loadedArray;
        MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
        
}

BluetoothEdrDemodResults BluetoothTest::BTEdrEvmTest()
{   
    //VSA.Math.AppendCopy(MeasuredTimeDomainWaveform, 10);
    //printBTwave(MeasuredTimeDomainWaveform);
    //opts.numberOfBurstsToAnalyze = 5;
    VSA.BT.EdrDemodulation(MeasuredTimeDomainWaveform, 16e6, resultsEdr, 0, true);
    return resultsEdr;
}

BoolS BTWhiteningCheck(FloatS1D &measuredArray, FloatS1D &bits, FloatS sampleRate, bool debug=false)
{
    FloatS        centerFreq            (1e6);
    IntS          OSR                   = sampleRate/1e6;
    FloatS        freqDev               (250e3);
    FloatS        threshold             (freqDev/5);
    FloatS1D      zeroHoldSignal        (bits.GetSize()*OSR);
    IntS          holdIndex             (0);
    FloatS1D      burstSpectrum;
    FloatS1D      matchedArray;
    IntS          holdLength;
    FloatS1D      powerEnv;
    FloatS1D      powerInfo;
    FloatS        powerThreshold;  
    
    
    if ( (int)sampleRate % (int)centerFreq != 0)
    { std::cout << "ERROR! sample rate should be multiple of 1 MHz. " << std::endl; }
    

    VSA.Math.Envelope                   (measuredArray, powerEnv);
    powerInfo                         = MATH.Xtrm(powerEnv);
    powerThreshold                    = powerInfo[0]*pow(10,-1.5);
    
    FloatS1D      scalingArray          (powerEnv.GetSize());
    for(int i = 0; i < powerEnv.GetSize(); ++i)
    {
        if ( powerEnv[i] >= powerThreshold) { scalingArray[i] = 1;}
        else                                { scalingArray[i] = 0;}
    }
    
 
    for ( IntS i = 0; i < bits.GetSize(); ++i)
    {
        if (i == 0)                             //signal begins in the center of the hold
            holdLength = OSR/2;
        else
            holdLength = OSR;
            
        for (IntS j = 0; j < holdLength; ++j)
        {   
            if (bits[i] == 1)
            {
                zeroHoldSignal[(holdIndex)] = freqDev;
            }
            else if(bits[i] == 0)
            {
                zeroHoldSignal[(holdIndex)] = -freqDev;
            }
            holdIndex = holdIndex + 1;
        }
    }

    VSA.Math.FrequencyVsTime            (measuredArray, sampleRate, burstSpectrum);
    
    burstSpectrum.Resize                (burstSpectrum.GetSize()+1);
    FloatS1D scaledSpectrum             = burstSpectrum*scalingArray;
    VSA.Math.Correlate                  (zeroHoldSignal, scaledSpectrum, matchedArray);
    
    FloatS1D    indexInfo               = MATH.Xtrm(matchedArray);
    IntS        startIndex              = indexInfo[1];
    
    FloatS    averageNegativeOffset             (0);
    FloatS    averagePositiveOffset             (0);
    FloatS    averageOffset;
    FloatS    negativeBitCount                  (0);
    FloatS    positiveBitCount                  (0);
    FloatS    totalNegativeOffset;
    FloatS    totalPositiveOffset;
    FloatS1D  comparisonValues                  (bits.GetSize());
    IntS      bitIndex                          (0);
    
    for (int i = 0; i < zeroHoldSignal.GetSize(); i = i + OSR)
    {
        if (zeroHoldSignal[i] > 0)
        {
            ++positiveBitCount;
            totalPositiveOffset           = totalPositiveOffset + zeroHoldSignal[i] - burstSpectrum[i+startIndex];
            comparisonValues[bitIndex]    = burstSpectrum[i+startIndex];
        }
        else if (zeroHoldSignal[i] < 0)
        {
            ++negativeBitCount;
            totalNegativeOffset           = totalNegativeOffset+ zeroHoldSignal[i] - burstSpectrum[i+startIndex];
            comparisonValues[bitIndex]    = burstSpectrum[i+startIndex];
        }
        ++bitIndex;
    }
    
    averagePositiveOffset                 = totalPositiveOffset/positiveBitCount;
    averageNegativeOffset                 = totalNegativeOffset/negativeBitCount;
    averageOffset                         = (averagePositiveOffset + averageNegativeOffset)/2;
      
    comparisonValues                      = comparisonValues + averageOffset;
    
    FloatS1D finalBits(comparisonValues.GetSize());
    
    for (int i = 0; i < comparisonValues.GetSize(); ++i)
    {
        if (comparisonValues[i] > threshold)
        {
            finalBits[i] = 1;
        }
        else if (comparisonValues[i] < -threshold)
        {
            finalBits[i] = 0;
        }
        else
        {
            finalBits[i] = -99;
        }
    }
    
    if(debug)
     {
        FloatS1D burstSpectrumShifted                      = burstSpectrum;
        burstSpectrumShifted = VSA.Math.SliceRealArray     (burstSpectrum, startIndex, zeroHoldSignal.GetSize());
        std::vector <double> difference;
        for (int i = 0; i < zeroHoldSignal.GetSize(); i = i + OSR)
        {
            difference.push_back(zeroHoldSignal[i] - burstSpectrum[i+startIndex]);
        }
        StringS google("<body bgcolor=#000000><font color=white><table><tr><td>data1</td><td>data2</td></tr></table></font></body>");
        
        VSAPlotter::PLOT.SetGlobalBackgroundColor(16);
        
        VSAPlotter::PLOT.LockedLine     ("Debug","Timing Search", "tag"  , zeroHoldSignal      , 0 , 0 , 40, 50);
        VSAPlotter::PLOT.LockedLine     ("Debug","Timing Search", "tag2" , burstSpectrumShifted, 0 , 0 , 40, 50);
        VSAPlotter::PLOT.LockedLine     ("Debug","DC removed"   , "tag"  , comparisonValues    , 0 , 50, 40, 50);
        VSAPlotter::PLOT.LockedLine     ("Debug","Correlation"  , "tag"  , matchedArray        , 41, 0 , 40, 33);
        VSAPlotter::PLOT.LockedLine     ("Debug","Envelope"     , "tag"  , powerEnv            , 41, 33, 40, 33);
        VSAPlotter::PLOT.LockedLine     ("Debug","Spectrum"     , "tag"  , scaledSpectrum      , 41, 66, 40, 33);
        
        StringS htmlText;
        char buff[1000];
        htmlText = "<html><head></head><body bgcolor=\"black\"><p>&nbsp;</p>";
        htmlText += "<table border=\"0\" cellspacing=\"2\" cellpadding=\"2\" align=\"left\"><caption>Summary</caption>";

        // Site column text
        htmlText += "<tbody><tr><td>&nbsp;</td><font color=\"yellow\">";
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">Bluetooth Parameters</td>");
        htmlText += buff;
        
        htmlText += "</font></tr>";
        
         //Sample rate
        
        
        //OSR
        htmlText += "<font color=\"white\"><tr><td nowrap=\"nowrap\">Over Sampling Ratio</td>";
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%u</td>", OSR.GetScalarValue());
        htmlText += buff;
        htmlText += "</tr>";
        
        htmlText += "<tr><td nowrap=\"nowrap\">Sample Rate (MHz)</td>";
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%1.1f</td>", (sampleRate/1e6).GetScalarValue());
        htmlText += buff;
        htmlText += "</tr>";
        
        htmlText += "<tr><td nowrap=\"nowrap\">Positive Frequency Offset</td>";
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%1.1f</td>", averagePositiveOffset.GetScalarValue());
        htmlText += buff;
        htmlText += "</tr>";
        
        htmlText += "<tr><td nowrap=\"nowrap\">Negative Frequency Offset</td>";
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%1.1f</td>", averageNegativeOffset.GetScalarValue());
        htmlText += buff;
        htmlText += "</tr>";
        
        htmlText += "<tr><td nowrap=\"nowrap\">Average Frequency Offset</td>";
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">%1.1f</td>", averageOffset.GetScalarValue());
        htmlText += buff;
        htmlText += "</tr>";

        htmlText += "<tr><td nowrap=\"nowrap\">------------</td>";
        snprintf(buff, 1000, "<td nowrap=\"nowrap\">--------</td>" );
        htmlText += buff;
        htmlText += "</tr>";

        htmlText += "</tr>";
        htmlText += "</font></tbody></table></body></html>";
        VSAPlotter::PLOT.LockedHTML     ("Debug","HTML"         , htmlText                       , 82, 0 , 18, 100);

     }
     
     //VSAPlotter::PLOT.BasicLine("Comapre", "Bit Error", "tag1", bits);
     //VSAPlotter::PLOT.BasicLine("Comapre", "Bit Error", "tag2", finalBits);
     //VSAPlotter::PLOT.BasicLine("threshold", "line", "tag", comparisonValues);

    if (finalBits == bits) {return true;}
    else                   {return false;}

}

BoolM BTWhiteningCheck(FloatM1D &measuredArray, FloatM1D &bits, FloatS sampleRate, bool debug=false)
{
    BoolS resultTemp;
    BoolM result(false);
    FloatS1D measuredArrayTemp(measuredArray.GetSize());
    FloatS1D bitsTemp(bits.GetSize());
    
    for(SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
    {
        measuredArrayTemp = measuredArray[*si];
        bitsTemp = bits[*si];
        
        resultTemp = BTWhiteningCheck(measuredArrayTemp, bitsTemp, sampleRate, debug);
        result[*si] = resultTemp;
    }
    return result;
}

void whiteningCheck() 
{
    BluetoothWaveformData whitenData;
    whitenData.LoadFromFile("myWave", "/u/lzakrajs/Waveforms/Bluetooth/TX_Captures_20180514/BTLE_PDU0x0F_1slot_32xOSRSrc.urf");
    FloatS1D realArray;
   VSA.Math.GetFloatArray("/u/lzakrajs/Documents/Qorvo-BLE-Packet-Ch20-Site11-Whitened-32MSPS-5000smpl_IQdata.csv", realArray,AsciiCsv);
   
    FloatS sampleRate = 32e6;
    
    double packetType1[128] = {0, 1, 0, 1, 0, 1, 0, 1,
                          0, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 0, 1, 0, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 1,
                          0, 0, 1, 0, 1, 1, 0, 0,
                          1, 1, 0, 0, 1, 0, 1, 0,
                          1, 1, 0, 0, 0, 1, 1, 0,
                          0, 0, 1, 0, 0, 0, 1, 1,
                          
                          0, 1, 0, 0, 0, 1, 0, 1,
                          0, 1, 0, 0, 1, 0, 0, 0,
                          1, 1, 1, 0, 0, 1, 1, 0,
                          0, 1, 1, 0, 1, 0, 1, 0,
                          0, 1, 1, 1, 1, 0, 1, 0, 
                          1, 0, 1, 1, 1, 0, 0, 1,
                          0, 1, 0, 0, 0, 1, 1, 0};
    FloatS1D preamble1D = packetType1;
    FloatM1D preamble = preamble;
    
    
    
    
    FloatM1D bluetoothWaveform;
    
    VSA.Math.InterleaveComplex(whitenData.iArray, whitenData.qArray, bluetoothWaveform);
    FloatS1D bluetoothWaveform1D = bluetoothWaveform[SITE_1];
   
    ProfileTT::SnapProfileTTime("Begin whitening check");
    BoolM result = BTWhiteningCheck(bluetoothWaveform, preamble, sampleRate, false);
    ProfileTT::SnapProfileTTime("End whitening check");
    /*
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;
    VSA.BT.LeDemodulation(bluetoothWaveform, 32MHz, results, opts, true);
    */
    //BoolS result(false);
    
    FloatS1D profTimes;
    StringS1D timeStrings;
    TMResultM localResult;
    ProfileTT::GetProfileTTimes(profTimes, timeStrings);
    timeStrings.Print();
    profTimes.Print();
    result.Print();
    
    DLOGMOD.ValueLS 		( profTimes[0]   	, 9992  , localResult );
    DLOGMOD.ValueLS 		( profTimes[1]   	, 9993  , localResult );
    //DLOGMOD.ValueLS 		( profTimes[2]   	, 9994  , localResult );
    //DLOGMOD.ValueLS 		( profTimes[3]   	, 9995  , localResult );
    //DLOGMOD.ValueLS 		( profTimes[4]   	, 9996  , localResult );

//DLOGMOD.ValueLS 		( profTimes[2]   	, 9997  , localResult );
    
    result.Print();
}

void cleanWhitenPackets()
{
    FloatS1D whitenedPackets;
    VSA.Math.GetFloatArray("/u/lzakrajs/Documents/Qorvo-BLE-Packet-Ch20-Site11-Whitened-32MSPS-5000smpl_IQdata.csv", whitenedPackets,AsciiCsv);
    VSAPlotter::PLOT.BasicLine("wavemeasured", "loopback", "tag", whitenedPackets);
    
    FloatS1D whitenedEnv;
    VSA.Math.Envelope(whitenedPackets, whitenedEnv);
    VSAPlotter::PLOT.BasicLine("Env", "envelope", "tag", whitenedEnv*8.75e6);
    
    FloatM1D whitenedTimeM = whitenedPackets;
    RfPowerSpectrum spec;
    spec.CreateFromCplxTime(whitenedTimeM, 32e6, 1e3, 0.0);
    spec.Plot();
    
    FloatS1D whitenedSpectrum;
    VSA.Math.FrequencyVsTime(whitenedPackets, 32e6, whitenedSpectrum);
    //VSAPlotter::PLOT.BasicLine("Original Frequency v Time", "Unfiltered Input", "tag", whitenedSpectrum);
    VSAPlotter::PLOT.BasicLine("Env", "envelope", "tag2", whitenedSpectrum);
    
    FloatS1D    coefficients(4*32);
    FloatS      btProduct(0.5);
    VSA.Math.GaussianImpulse(btProduct, 12345, 32, coefficients);
    FloatS1D filteredWave = MATH.FirFilter(whitenedSpectrum, coefficients);
    VSAPlotter::PLOT.BasicLine("FreqVTime", "Filtered Input", "tag", filteredWave);
    
    
    
    //Retrieve the demodulated bit stream   
     IntS        packetSize             (0);
     IntS        dataStart              (597);
     FloatS      detectorThreshold      (50000);   //chosen  based on bluetooth 240 kHz freq offset
     FloatS1D    bitComparison          (filteredWave.GetSize(), 0);
     std::vector <FloatS>    bitStream;
     
     for (IntS j = dataStart; j < 4664; j = j + 32)
     {
        bitComparison[j] = filteredWave[j];
        
     }
     
VSAPlotter::PLOT.BasicLine("FreqVTime", "Filtered Input", "tag2", bitComparison);
    
     
     for (int j = 0; j < bitComparison.GetSize(); ++j)
     {
        if (bitComparison[j] > detectorThreshold) 
        {
            bitStream.push_back(1);
        }
        
        if(bitComparison[j] < -detectorThreshold) 
        {
        bitStream.push_back(-1);
        
        }
     }
     
////////////////////////////////////////////////////////////////////////////////////////////////
//Zero order hold sampling 
    IntS OSR(32);
    //FloatS1D OSRbits(bitStream.size());
    FloatS1D zeroHoldSignal(bitStream.size()*OSR);
    FloatS bit;
    for ( IntS i = 0; i < bitStream.size(); ++i)
    {
        //OSRbits[i] = bitStream[i];
        for (IntS j = 0; j < OSR; ++j)
        {            
            zeroHoldSignal[(i*OSR+j)] = bitStream[i];
        }
    }
    VSAPlotter::PLOT.BasicLine("Upsampled bits","Zero Order Hold signal", "tag", zeroHoldSignal);
   ////////////////////////////////////////////////////////////////////////////////////////////////////
    //Replication of device characteristics
    IntS freqRampSize(2);
    IntS deviceStartSize(15*32+16);
    FloatS1D deviceOut(freqRampSize*32, 0);
    deviceOut.Resize(deviceStartSize + zeroHoldSignal.GetSize());
    
    for (IntS i = deviceStartSize; i <  deviceOut.GetSize(); ++i)
    {
        
        deviceOut[i] = zeroHoldSignal[i - deviceStartSize];
    }
    
    
    VSAPlotter::PLOT.BasicLine("device out","frequency output of device", "tag", deviceOut);
    
    FloatS      symbolPadding = OSR;
    FloatS      padding(coefficients.GetSize()/2);
    FloatS1D    filteredFinal;
    FloatS1D    filteringStep;
    
    deviceOut.Resize(deviceOut.GetSize() + padding);
    VSA.Math.GaussianImpulse(btProduct, 12345, OSR, coefficients);
    //filteredWave = MATH.FirFilter(zeroHoldSignal, coefficients);
    
    //filteredFinal = filteredWave.Slice((padding-1), (filteredWave.GetSize()-1));

    FloatS frameSize;
    frameSize = deviceOut.GetSize() + symbolPadding*3;
    FloatS1D btFrame(frameSize, 0);
    for (IntS i = 0; i < frameSize;  ++i)
    {
        if ((i >= symbolPadding) && (i < symbolPadding+deviceOut.GetSize()))
        {
            btFrame[i] = deviceOut[i-symbolPadding];
        }
    }
    filteringStep = MATH.FirFilter(btFrame, coefficients);
    filteredFinal = filteringStep.Slice((padding-1), (filteringStep.GetSize()-1));
   
VSAPlotter::PLOT.BasicLine("Filtering Step","Gaussian Impulse Filter", "tag", filteredFinal);

/////////////////////////////////////////////////////////////////////////////////////////////////
//Integration
    FloatS1D integratedWave(filteredFinal.GetSize());
    
    FloatS N;
    FloatS intPeriod = OSR;
    FloatS scalingFactor = .25/OSR*2*3.1415;

    for (IntS i = 0; i < filteredFinal.GetSize(); ++i)
    {
        FloatS sum(0.0);
        for (IntS j = 0; j < i; ++j)
        {
            sum = sum + filteredFinal[j];
        }
        N = i.GetFloatS();
        integratedWave[i] = scalingFactor*sum;
       
    }
    
//VSAPlotter::PLOT.BasicLine("Integrated Data","Integrated wave", "inttag", integratedWave);

////////////////////////////////////////////////////////////////////////////////////////////////////
//build a power envolope window
FloatS1D windowedWave;
VSA.Math.BuildBurstTaperWindow(integratedWave.GetSize(), symbolPadding, TAPER_COSINE, windowedWave);


    FloatS1D bt_I;
    FloatS1D bt_Q;
   
    bt_I = MATH.Cos(integratedWave);
    bt_Q = MATH.Sin(integratedWave);
    
    bt_I = bt_I*windowedWave;
    bt_Q = bt_Q*windowedWave;
    
    FloatS burstPadding;
    IntS finalSize;
    burstPadding = .000625*OSR*1e6;
    IntS burstExtend = burstPadding;
    finalSize = bt_I.GetSize() + burstExtend;
    bt_I.Resize(burstExtend);
    bt_Q.Resize(burstExtend);
    
    ////////////////////////////////////////////////////////////////////////////////////////////////////
    //VSA.Math.WriteFloatArray("/u/lzakrajs/Waveforms/Bluetooth/Qorvo_whitened_packets/BtLE_Ch39_whitened_packet_20000samples_32MHzFs_i.bin", bt_I);
    //VSA.Math.WriteFloatArray("/u/lzakrajs/Waveforms/Bluetooth/Qorvo_whitened_packets/BtLE_Ch39_whitened_packet_20000samples_32MHzFs_q.bin", bt_Q);
    FloatS1D cleaned;
    FloatS1D cleanedFreq;
    FloatS1D cleanedEnv;
    VSA.Math.InterleaveComplex(bt_I, bt_Q, cleaned);
    VSA.Math.FrequencyVsTime(cleaned, 32e6, cleanedFreq);
    VSA.Math.Envelope(cleaned, cleanedEnv);
    VSAPlotter::PLOT.BasicLine("Output Packet", "Frequency vs Time Plot", "tag", cleanedFreq);
    VSA.Math.TimeDelay(whitenedSpectrum, 32e6, 0.5e-6);
    VSA.Math.TimeDelay(whitenedEnv, 32e6, 0.5e-6);
    VSAPlotter::PLOT.BasicLine("Output Packet", "Frequency vs Time Plot", "tag2", whitenedSpectrum);
    VSAPlotter::PLOT.BasicLine("Output Packet", "Frequency vs Time Plot", "tag3", whitenedEnv*8.75e6);
    VSAPlotter::PLOT.BasicLine("Output Packet", "Frequency vs Time Plot", "tag4", cleanedEnv*250000);

    
}

void checkBT()
{

    BluetoothWaveformData  myWave;
    myWave.LoadFromFile("wave", "/u/lzakrajs/Waveforms/Bluetooth/Qorvo_whitened_packets/BTLE_Ch0_whitened_packet_32xOSRSrc.urf");
    FloatM1D Wave;
    VSA.Math.InterleaveComplex(myWave.iArray, myWave.qArray, Wave);
    FloatS1D freq1;
    VSA.Math.FrequencyVsTime(Wave[SITE_1], 32e6, freq1);
    
     BluetoothWaveformData  myWave2;
    myWave2.LoadFromFile("wave2", "/u/lzakrajs/Waveforms/Bluetooth/Qorvo_whitened_packets/BTLE_Ch20_whitened_packet_32xOSRSrc.urf");
    FloatM1D Wave2;
    VSA.Math.InterleaveComplex(myWave2.iArray, myWave2.qArray, Wave2);
    FloatS1D freq2;
    VSA.Math.FrequencyVsTime(Wave2[SITE_1], 32e6, freq2);
    
     BluetoothWaveformData  myWave3;
    myWave3.LoadFromFile("wave3", "/u/lzakrajs/Waveforms/Bluetooth/Qorvo_whitened_packets/BTLE_Ch39_whitened_packet_32xOSRSrc.urf");
    FloatM1D Wave3;
    myWave3.iArray.Print();
    
    VSA.Math.InterleaveComplex(myWave3.iArray, myWave3.qArray, Wave3);
    FloatS1D freq3;
    VSA.Math.FrequencyVsTime(Wave3[SITE_1], 32e6, freq3);
    VSAPlotter::PLOT.SetGlobalBackgroundColor(16);
    VSAPlotter::PLOT.BasicLine("Compare", "Frequency vs Time Plot", "tag1", freq1);
    //VSAPlotter::PLOT.BasicLine("Compare", "Frequency vs Time Plot", "tag2", freq2);
    //VSAPlotter::PLOT.BasicLine("Compare", "Frequency vs Time Plot", "tag3", freq3);
    
    RfPowerSpectrum spec;
    spec.CreateFromCplxTime(Wave2, 32e6, 1e3, 0.0);
    //spec.Plot();
    /*
    FloatS1D whitenedPackets;
    VSA.Math.GetFloatArray("/u/lzakrajs/Documents/Qorvo-BLE-Packet-Ch0-Site11-Whitened-32MSPS-5000smpl_IQdata.csv", whitenedPackets,AsciiCsv);
    VSAPlotter::PLOT.BasicLine("wavemeasured", "loopback", "tag", whitenedPackets);
    */
   
    
    FloatS1D whitenedPackets2;
    VSA.Math.GetFloatArray("/u/lzakrajs/Documents/K8_ch11_wPat2_Fc_2424MHz_capt_60000_Fs_32MHz_1.bin", whitenedPackets2);
    RfPowerSpectrum mySpec;
    
    VSA.Math.FrequencyVsTime(whitenedPackets2, 32e6, freq1);
    VSAPlotter::PLOT.BasicLine("output in freq", "data out in freq", "tag2", freq1);
   /*
    BluetoothLeDemodResults results;
    BluetoothLeDemodOptions opts;
    FloatM1D packet2 = whitenedPackets2;
    mySpec.CreateFromCplxTime(Wave, 32MHz, 10kHz, 0.0);
    //pts.disablePacketLengthMask = true;
    //mySpec.Plot();
    //opts.numberOfBurstsToAnalyze=1;
    VSA.Math.TimeDelay(Wave, 32MHz, 300us);
    VSA.BT.LeDemodulation(packet2, 32MHz, results, opts, true);
    */
}
#if 0
FloatS1D createDPSK()
{

    FloatS dataBit(0);
    IntS OSR(16);
    std::vector<FloatS> sync     {0,1,1,1,0,1,1,1,0,1,1,1,1,1,0,1,0,1,0,1};
    std::vector<FloatS> llid     {0,1};
    std::vector<FloatS> flow     {1};
    std::vector<FloatS> length   {0,0,1,0,0,1,0,0,0,0};//37
    std::vector<FloatS> rfu      {0,0,0};
    std::vector<FloatS> crc;
    std::vector<FloatS> trailer  {0,0,0,0};
    std::vector<FloatS> data;
    
    IntS crcLength(16);
    for (IntS i = 0; i < crcLength; ++i)
    {
        dataBit = rand()%2;
        crc.push_back(dataBit);
    }
    
    IntS dataLength(38*8);
    for (IntS i = 0; i < dataLength; ++i)
    {
        dataBit = rand()%2;
        data.push_back(dataBit);
    }
    
    IntS btWaveSize = sync.size() + llid.size() + flow.size() + length.size() + rfu.size()+ data.size() + crc.size() + trailer.size();
    FloatS1D btWave(btWaveSize);
    IntS index;
    for (IntS i = 0; i < sync.size(); ++i)
    {
        btWave[i] = sync[i];
    }
    index = sync.size();
    for (IntS i = 0; i < llid.size(); ++i)
    {
        btWave[i+index] = llid[i];
    }
    index = index + llid.size();
    for (IntS i = 0; i < flow.size(); ++i)
    {
        btWave[i+index] = flow[i];
    }
    index = index + flow.size();
    for (IntS i = 0; i < length.size(); ++i)
    {
        btWave[i+index] = length[i];
    }
    index = index + length.size();
    for (IntS i = 0; i < rfu.size(); ++i)
    {
        btWave[i+index] = rfu[i];
    }
    index = index + rfu.size();
    for (IntS i = 0; i < data.size(); ++i)
    {
        btWave[i+index] = data[i];
    }
    index = index + data.size();
    for (IntS i = 0; i < crc.size(); ++i)
    {
        btWave[i+index] = crc[i];
    }
    index = index + crc.size();
    for (IntS i = 0; i < trailer.size(); ++i)
    {
        btWave[i+index] = trailer[i];
    }
    
    const double pi = 3.1415926535897;
    FloatS initPhase(pi/4);
    FloatS1D phase(btWave.GetSize()/2+1);
    phase[0] = initPhase;
    IntS j(1);
    for (IntS i = 0; i < btWave.GetSize(); i = i + 2)
    {
    
        if (btWave[i] == 0 && btWave[i+1] == 0 )
        {
            phase[j] = pi/4;
        }
        else if (btWave[i] == 0 && btWave[i+1] == 1)
        {
            phase[j] = 3*pi/4;
        }
        else if (btWave[i] == 1 && btWave[i+1] == 1)
        {
            phase[j] = -3*pi/4;
        }
        else if (btWave[i] == 1 && btWave[i+1] == 0)
        {
            phase[j] = -pi/4;
        }
        ++j;
     }
     FloatS1D iArray(phase.GetSize());
     FloatS1D qArray(phase.GetSize());
     
     iArray = MATH.Cos(phase);
     qArray = MATH.Sin(phase);
     
     FloatS1D ibbSamples(OSR*phase.GetSize());
     FloatS1D qbbSamples(OSR*phase.GetSize());
     
     //FloatS phaseIncrement(2*pi/OSR);
     for (IntS i = 0; i < phase.GetSize(); ++i)
     {
        for (IntS j = 0; j < OSR; ++j)
        {
            
        ibbSamples[i*OSR+j] = iArray[i];
        qbbSamples[i*OSR+j] = qArray[i];
        }
     }
     
     FloatS1D wave(ibbSamples.GetSize());
     
     wave = iArray + qArray;
     
     FloatS1D filter(65);
     FloatS filterOSR(16.0);
     FloatS filterBeta(0.4);
     VSA.Math.BuildCosineFilter(FILTER_RRC, filterOSR, filterBeta, filter);
     FloatS1D filteredI;
     FloatS1D filteredQ;
     IntS shiftSize(ibbSamples.GetSize());
     ibbSamples.Resize(ibbSamples.GetSize() + 65);
     qbbSamples.Resize(qbbSamples.GetSize() + 65);
     filteredI = MATH.FirFilter(ibbSamples, filter);
     filteredQ = MATH.FirFilter(qbbSamples, filter);
       
     FloatS1D answer;
     FloatS1D shiftedFilterOutI = VSA.Math.SliceRealArray     (filteredI, 32, shiftSize);
     FloatS1D shiftedFilterOutQ = VSA.Math.SliceRealArray     (filteredQ, 32, shiftSize);
     VSA.Math.InterleaveComplex(shiftedFilterOutI, shiftedFilterOutQ, answer);
    
     VSAPlotter::PLOT.BasicLine("sine","dpsk", "tag", ibbSamples);
     VSAPlotter::PLOT.BasicLine("sine","dpsk", "tag2", shiftedFilterOutI);
     VSAPlotter::PLOT.BasicLine("phase","phase plot", "tag", phase);
        

     return answer;   
}
#endif
#if 0
FloatS1D createGFSK()
{

    std::vector<FloatS> preamble     {1,0,1,0,1};
    std::vector<FloatS> randGFSK;
    
    IntS dataLength(121);
    FloatS dataBit(0);
    for (IntS i = 0; i < dataLength; ++i)
    {
        dataBit = rand()%2;
        randGFSK.push_back(dataBit);
    }
    
     IntS btWaveSize = preamble.size() + randGFSK.size();
    FloatS1D btWave(btWaveSize);
    IntS index;
    for (IntS i = 0; i < preamble.size(); ++i)
    {
        btWave[i] = preamble[i];
    }
    index = preamble.size();
    for (IntS i = 0; i < randGFSK.size(); ++i)
    {
        btWave[i+index] = randGFSK[i];
    }
    
for (IntS i = 0; i < btWave.GetSize(); ++i)
    {
        if (btWave[i] == 0) { btWave[i] = -1;}
    }
    
    
    IntS OSR(16);
    
    FloatS1D zeroHoldSignal(btWave.GetSize()*OSR);
    FloatS bit;
    for ( IntS i = 0; i < btWave.GetSize(); ++i)
    {
        
        for (IntS j = 0; j < OSR; ++j)
        {            
            zeroHoldSignal[(i*OSR+j)] = btWave[i];
        }
    }
    //VSAPlotter::PLOT.BasicLine("Upsampled bits","Zero Order Hold signal", "tag", zeroHoldSignal);
    
    FloatS1D    coefficients(4*OSR);
    FloatS      btProduct(0.5);
    FloatS      symbolPadding = OSR*8;
    FloatS      padding(coefficients.GetSize()/2);
    FloatS1D    filteredFinal;
    FloatS1D filteredWave;
    
    zeroHoldSignal.Resize(zeroHoldSignal.GetSize() + padding);
    VSA.Math.GaussianImpulse(btProduct, 12345, OSR, coefficients);
    //filteredWave = MATH.FirFilter(zeroHoldSignal, coefficients);
    
    //filteredFinal = filteredWave.Slice((padding-1), (filteredWave.GetSize()-1));

    FloatS frameSize;
    frameSize = zeroHoldSignal.GetSize() + symbolPadding*2;
    FloatS1D btFrame(frameSize, 0);
    for (IntS i = 0; i < frameSize;  ++i)
    {
        if ((i >= symbolPadding) && (i < symbolPadding+zeroHoldSignal.GetSize()))
        {
            btFrame[i] = zeroHoldSignal[i-symbolPadding];
        }
    }
    filteredWave = MATH.FirFilter(btFrame, coefficients);
    filteredFinal = filteredWave.Slice((padding-1), (filteredWave.GetSize()-1));
   
//VSAPlotter::PLOT.BasicLine("Filtering Step","Gaussian Impulse Filter", "tag", filteredFinal);


/////////////////////////////////////////////////////////////////////////////////////////////////
//Integration
    FloatS1D integratedWave(filteredFinal.GetSize());
    
    FloatS N;
    FloatS intPeriod = OSR;
    FloatS scalingFactor = .25/OSR*2*3.1415;

    for (IntS i = 0; i < filteredFinal.GetSize(); ++i)
    {
        FloatS sum(0.0);
        for (IntS j = 0; j < i; ++j)
        {
            sum = sum + filteredFinal[j];
        }
        N = i.GetFloatS();
        integratedWave[i] = scalingFactor*sum;
       
    }
    
//VSAPlotter::PLOT.BasicLine("Integrated Data","Integrated wave", "inttag", integratedWave);

////////////////////////////////////////////////////////////////////////////////////////////////////
//build a power envolope window
FloatS1D windowedWave;
//VSA.Math.BuildBurstTaperWindow(integratedWave.GetSize(), symbolPadding, TAPER_COSINE, windowedWave);


    FloatS1D bt_I;
    FloatS1D bt_Q;
   
    bt_I = MATH.Cos(integratedWave);
    bt_Q = MATH.Sin(integratedWave);
    
    FloatS1D answer;
    VSA.Math.InterleaveComplex(bt_I, bt_Q, answer);
    return answer;
    
}
#endif
void createBtEdrPacket()
{/*
    FloatS1D gfskPart;
    FloatS1D dpskPart;
    
    gfskPart = createGFSK();
    dpskPart = createDPSK();
    
    FloatS1D guardTime(320,0);
    
    IntS btWaveSize = gfskPart.GetSize() + guardTime.GetSize() + dpskPart.GetSize();
    FloatS1D btWave(btWaveSize);
    IntS index;
    for (IntS i = 0; i < gfskPart.GetSize(); ++i)
    {
        btWave[i] = gfskPart[i];
    }
    index = gfskPart.GetSize();
    for (IntS i = 0; i < guardTime.GetSize(); ++i)
    {
        btWave[i+index] = guardTime[i];
    }
    index = index + guardTime.GetSize();
    for (IntS i = 0; i < dpskPart.GetSize(); ++i)
    {
        btWave[i+index] = dpskPart[i];
    }
    
    btWave.Resize(btWaveSize + 5886);
    VSA.Math.TimeDelay(btWave, 16MHz, 50us);
    FloatM1D finalWave = btWave;
    
    VSA.Math.WriteFloatArray("/u/lzakrajs/Projects/MergedModSQAu1709/Libraries/Demod_Test_Bluetooth/waveforms/BTEDR_TestWaveTemp.bin", btWave);
    BluetoothEdrDemodOptions options;
    BluetoothEdrDemodResults results;
    VSA.BT.EdrDemodulation(finalWave, 16MHz, results, options, 0, true);
    */
}

FloatS1D rfDutRxWaveform(FloatS1D &freqs, FloatS startFreq, FloatS refLevel, FloatS freqTestLevel)
{
    IntS    numFreqs            (freqs.GetSize());
    FloatS  sampleRate          (200e6);
    FloatS  freqWidth           (1000e-6);
    FloatS  syncWidth           (4000e-6);
    FloatS  syncHighLevel       = CONV.dBmToVolts(FloatS(0.0), 50.0); //-30dBm
    FloatS  syncLowLevel        = CONV.dBmToVolts(FloatS(-50), 50); //-80dBm
    FloatS  freqHighLevel       = CONV.dBmToVolts(FloatS(-30), 50); //-60dBm
    
    FloatS  waveformPeriod      = syncWidth + freqWidth*numFreqs;
    FloatS  waveformSamples     = sampleRate*waveformPeriod;
    
    IntS  numSlices             = waveformPeriod/500e-6;
    IntS  sliceSamples          = sampleRate*500e-6;
    FloatS1D levels             (numSlices, freqHighLevel);
    
                               
    
    levels[0] = syncHighLevel;
    levels[1] = syncLowLevel;
    levels[2] = syncHighLevel;
    levels[3] = syncLowLevel;
    levels[4] = syncHighLevel;
    levels[5] = 0.0;
    levels[6] = 0.0;
    levels[7] = 0.0;
    
    FloatS1D iArray(waveformSamples);
    FloatS1D qArray(waveformSamples);
    
    for (IntS i = 0; i < levels.GetSize(); ++i)
    {
        for (IntS j = 0; j < sliceSamples; ++j)
        {
            iArray[i*sliceSamples+j] = levels[i]*MATH.Cos(0.0);
            qArray[i*sliceSamples+j] = levels[i]*MATH.Sin(0.0);
        }
    }
    
    FloatS1D rxWaveform;
    VSA.Math.InterleaveComplex(iArray, qArray, rxWaveform);
    
    FloatS freqSliceSamples = sliceSamples*2;
    FloatS offsetFreq(0.0);
    FloatS1D  slice(freqSliceSamples*2);
    for (IntS i = 0; i < freqs.GetSize(); ++i)
    {
        offsetFreq = freqs[i] - startFreq;
        if (offsetFreq > 10)
        {
            VP.Pick(rxWaveform, (i+4)*2*freqSliceSamples, 1, slice, 0, 1, freqSliceSamples*2);
            VSA.Math.FrequencyCorrect(slice, sampleRate, -offsetFreq);
            VP.Pick(slice, 0, 1, rxWaveform, (i+4)*2*freqSliceSamples, 1, freqSliceSamples*2);
        }
        
    }
    
    return rxWaveform;
    
}

void DutCalRx()
{
    FloatS1D freqList(10);
            freqList[0] =   1805.7e6;
            freqList[1] =   1824.2e6; 
            freqList[2] =   1842.5e6; 
            freqList[3] =   1861.0e6; 
            freqList[4] =   1879.3e6; 
            freqList[5] =   1930.7e6; 
            freqList[6] =   1946.6e6; 
            freqList[7] =   1962.5e6; 
            freqList[8] =   1978.4e6; 
            freqList[9] =   1994.3e6;
    FloatS1D rxWaveform;                           
    rxWaveform = rfDutRxWaveform(freqList, 1805.7e6, 0.0, -60);
    FloatM1D rxWaveformM = rxWaveform;
    RfEnvelope env;
    env.CreateFromCplxTime(rxWaveformM, 400e6);
    env.Plot();
    
    RfPowerSpectrum spec;
    spec.CreateFromCplxTime(rxWaveformM, 300e6, 1e3, 1805.7e6);
    spec.Plot();
    
    VSAPlotter::PLOT.BasicLine("DUT Cal Packet", "RX", "tag", rxWaveform);
    
}


TMResultM oldBLEDemodTest1()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_custom_10bursts_x0F_fs32M.urf";

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 10; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatM expectedAverageBurstPower = 10; const FloatM expectedAverageBurstPowerDelta = 0.1;
    const FloatM expectedDeltaF1Average = 250392; const FloatM expectedF1AverageDelta = 1;
    const FloatM expectedPeakBurstPower = 10; const FloatM expectedPeakBurstPowerDelta = 0.1;
    const FloatM expectedMaximumDeltaF1Max = 250414; const FloatM expectedMaximumDeltaF1MaxDelta = 1;
    const FloatM expectedMinimumDeltaF1Max = 250369; const FloatM expectedMinimumDeltaF1MaxDelta = 1;
    const FloatM expectedF0Average = -111.943; const FloatM expectedF0AverageDelta = 0.1;
    const FloatM expectedMaximumFn = 0; const FloatM expectedMaximumFnDelta = 0.0001;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl;
    
    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl;
    
    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest1 Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM oldBLEDemodTest2()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_custom_20bursts_xAA_x0F_fs32M.urf";

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 20; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatM expectedAverageBurstPower = 10; const FloatM expectedAverageBurstPowerDelta = 0.1;
    const FloatM expectedDeltaF1Average = 250392; const FloatM expectedF1AverageDelta = 1;
    const FloatM expectedDeltaF2Average = 226607; const FloatM expectedF2AverageDelta = 1;
    const FloatM expectedMaximumF1F0Delta = 120.128; const FloatM expectedMaximumF1F0DeltaDelta = 1;
    const FloatM expectedMaximumDriftRate = 0.00818786 * 1e3; const FloatM expectedMaximumDriftRateDelta = 1;
    const FloatM expectedMaximumDriftFromF0 = 0.120128 * 1e3; const FloatM expectedMaximumDriftFromF0Delta = 1;
    const FloatM expectedMaximumFn = 8.18716; const FloatM expectedMaximumFnDelta = 0.1;
    const FloatM expectedMinimumFn = -111.941; const FloatM expectedMinimumFnDelta = 0.1;
    const FloatM expectedPeakBurstPower = 10; const FloatM expectedPeakBurstPowerDelta = 0.1;
    const FloatM expectedF0Average = -111.944; const FloatM expectedF0AverageDelta = 0.1;
    const FloatM expectedMaximumDeltaF1Max = 250414; const FloatM expectedMaximumDeltaF1MaxDelta = 1;
    const FloatM expectedMinimumDeltaF1Max = 250369; const FloatM expectedMinimumDeltaF1MaxDelta = 1;
    const FloatM expectedMaximumDeltaF2Max = 226607; const FloatM expectedMaximumDeltaF2MaxDelta = 1;
    const FloatM expectedMinimumDeltaF2Max = 226607; const FloatM expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.GetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.GetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.GetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.GetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.GetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.GetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.GetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest2 Result " << localTMResult << std::endl;

    return(localTMResult);
}


TMResultM oldBLEDemodTest3()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_custom_2bursts_xAA_fs32MHz_freqOffset.urf";

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 2; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatM expectedAverageBurstPower = 10; const FloatM expectedAverageBurstPowerDelta = 0.1;
    const FloatM expectedDeltaF1Average = 0; const FloatM expectedF1AverageDelta = 0.0001;
    const FloatM expectedDeltaF2Average = 226606; const FloatM expectedF2AverageDelta = 1;
    const FloatM expectedMaximumF1F0Delta = 120.131; const FloatM expectedMaximumF1F0DeltaDelta = 1;
    const FloatM expectedMaximumDriftRate = 0.00818786 * 1e3; const FloatM expectedMaximumDriftRateDelta = 1;
    const FloatM expectedMaximumDriftFromF0 = 0.120131 * 1e3; const FloatM expectedMaximumDriftFromF0Delta = 1;
    const FloatM expectedMaximumFn = 1008.14; const FloatM expectedMaximumFnDelta = 0.1;
    const FloatM expectedMinimumFn = -111.944; const FloatM expectedMinimumFnDelta = 0.1;
    const FloatM expectedPeakBurstPower = 10; const FloatM expectedPeakBurstPowerDelta = 0.1;
    const FloatM expectedF0Average = 388.165; const FloatM expectedF0AverageDelta = 0.1;
    const FloatM expectedMaximumDeltaF1Max = 0; const FloatM expectedMaximumDeltaF1MaxDelta = 0.0001;
    const FloatM expectedMinimumDeltaF1Max = 0; const FloatM expectedMinimumDeltaF1MaxDelta = 0.0001;
    const FloatM expectedMaximumDeltaF2Max = 226690; const FloatM expectedMaximumDeltaF2MaxDelta = 1;
    const FloatM expectedMinimumDeltaF2Max = 226523; const FloatM expectedMinimumDeltaF2MaxDelta = 1;
    const FloatM expectedDeltaF2Max99p9Pct = 226523; const FloatM expectedDeltaF2Max99p9PctDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.GetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.GetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.GetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.GetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.GetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.GetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.GetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF2Max99p9Pct = results.GetDeltaF2Max99p9Pct();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Max99p9Pct, expectedDeltaF2Max99p9Pct - expectedDeltaF2Max99p9PctDelta, expectedDeltaF2Max99p9Pct + expectedDeltaF2Max99p9PctDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Max99p9Pct: "     << expectedDeltaF2Max99p9Pct    << " Result "<<  DeltaF2Max99p9Pct       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest3 Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM oldBLEDemodTest4()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_custom_2bursts_x0F_xAA_fs32MHz_freqOffset.urf";

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 2; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 10; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 250392; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 226607; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 120.131; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0.00818785 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0.120131 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 8.18786; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -111.944; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 10; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 388.165; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 250424; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 250360; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 226607; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 226607; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.GetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.GetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.GetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.GetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.GetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.GetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.GetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest4 Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM oldBLEDemodTest5_1M_customer()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE1M_DF1_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 7; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.636127; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 253515; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedPeakBurstPower = 0.71681; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedMaximumDeltaF1Max = 282944; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 222168; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedF0Average = 3739.2; const FloatS expectedF0AverageDelta = 0.1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl;
    
    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl;
    
    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest5_1M_customer Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM oldBLEDemodTest6_1M_customer()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE1M_DF2_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 7; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.630117; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 231055; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 4230.179; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 4.105959 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 6.492239 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 4636.204; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -2310.523; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.700191; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 3389.273125; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 263941.498444; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 197124.181292; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.GetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.GetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.GetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.GetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.GetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.GetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.GetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest6_1M_customer Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM oldBLEDemodTest1_2M_customer()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_DF1_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;
    opts.symbolRate = BTLE_SYM_RATE_2M;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 8; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.636024; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 433338; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 0; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 0; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 0; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = 0; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.722424; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 2559.23; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 503343; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 365754; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 0; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 0; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.GetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.GetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.GetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.GetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.GetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.GetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.GetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest1_2M_customer Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM oldBLEDemodTest2_2M_customer()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_DF2_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;
    opts.symbolRate = BTLE_SYM_RATE_2M;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 7; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.629569; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 452525; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 7629.72; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 4.77452 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 10.2135 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 7716.57; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -3119.81; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.702136; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 4958.46; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 512640; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 387750; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.GetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.GetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.GetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.GetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.GetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.GetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.GetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest2_2M_customer Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM oldBLEDemodTest3_2M_customer()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_2ndSet_DF1_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;
    opts.symbolRate = BTLE_SYM_RATE_2M;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 8; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.642644; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 433209; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 0; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 0; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 0; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = 0; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.733611; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 3555.81; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 497751; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 372408; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 0; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 0; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.GetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.GetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.GetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.GetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.GetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.GetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.GetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest3_2M_customer Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM oldBLEDemodTest4_2M_customer()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_2ndSet_DF2_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
       
    BluetoothLeDemodResults     results;
    BluetoothLeDemodOptions     opts;
    opts.symbolRate = BTLE_SYM_RATE_2M;

    VSA.BT.LeDemodulation(BBTimeDomainWaveform, 32e6, results, opts, false);

    const UnsignedS expectedNumBurstsAnalyzed = 8; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.640351; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 452353; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 6847.91; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 3.82964 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 9.83578 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 8648.48; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -2415.48; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.713845; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 3362.38; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 511603; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 387551; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.GetNumberOfBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.GetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.GetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.GetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.GetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.GetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.GetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.GetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.GetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.GetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.GetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.GetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.GetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.GetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.GetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"oldBLEDemodTest4_2M_customer Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest1()
{
// RunTime.SetActiveSites(SITE_1 + SITE_2 + SITE_3 + SITE_4);
// RunTime.SetActiveSites(SITE_2);
// RunTime.SetActiveSites(SITE_3);
// RunTime.SetActiveSites(SITE_4);
// Sites SaveSites = ActiveSites;            // get a copy of ActiveSites so I can iterate on it
// for (SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1) {
//     // RunTime.SetActiveSites(*s1);
//     std::cout<<*s1<<std::endl;
// }

    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_custom_10bursts_x0F_fs32M.urf";
    FloatS sampleRate = 32e6;

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);

    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS period = myBTWave.GetBaseBandPeriodMax();
    IntS DigN = myBTWave.bbSamples;

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);
    
    const UnsignedS expectedNumBurstsAnalyzed = 10; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 10; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 250392; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedPeakBurstPower = 10; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedMaximumDeltaF1Max = 250414; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 250369; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedF0Average = -111.943; const FloatS expectedF0AverageDelta = 0.1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl;
    
    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl;
    
    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest1 Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest2()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_custom_20bursts_xAA_x0F_fs32M.urf";
    FloatS sampleRate = 32e6;

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS period = myBTWave.GetBaseBandPeriodMax();
    IntS DigN = myBTWave.bbSamples;

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 20; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatM expectedAverageBurstPower = 10; const FloatM expectedAverageBurstPowerDelta = 0.1;
    const FloatM expectedDeltaF1Average = 250392; const FloatM expectedF1AverageDelta = 1;
    const FloatM expectedDeltaF2Average = 226607; const FloatM expectedF2AverageDelta = 1;
    const FloatM expectedMaximumF1F0Delta = 120.128; const FloatM expectedMaximumF1F0DeltaDelta = 1;
    const FloatM expectedMaximumDriftRate = 0.00818786 * 1e3; const FloatM expectedMaximumDriftRateDelta = 1;
    const FloatM expectedMaximumDriftFromF0 = 0.120128 * 1e3; const FloatM expectedMaximumDriftFromF0Delta = 1;
    const FloatM expectedMaximumFn = 8.18716; const FloatM expectedMaximumFnDelta = 0.1;
    const FloatM expectedMinimumFn = -111.941; const FloatM expectedMinimumFnDelta = 0.1;
    const FloatM expectedPeakBurstPower = 10; const FloatM expectedPeakBurstPowerDelta = 0.1;
    const FloatM expectedF0Average = -111.944; const FloatM expectedF0AverageDelta = 0.1;
    const FloatM expectedMaximumDeltaF1Max = 250414; const FloatM expectedMaximumDeltaF1MaxDelta = 1;
    const FloatM expectedMinimumDeltaF1Max = 250369; const FloatM expectedMinimumDeltaF1MaxDelta = 1;
    const FloatM expectedMaximumDeltaF2Max = 226607; const FloatM expectedMaximumDeltaF2MaxDelta = 1;
    const FloatM expectedMinimumDeltaF2Max = 226607; const FloatM expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest2 Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest3()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_custom_2bursts_xAA_fs32MHz_freqOffset.urf";
    FloatS sampleRate = 32e6;

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS period = myBTWave.GetBaseBandPeriodMax();
    IntS DigN = myBTWave.bbSamples;

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 2; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatM expectedAverageBurstPower = 10; const FloatM expectedAverageBurstPowerDelta = 0.1;
    const FloatM expectedDeltaF1Average = 0; const FloatM expectedF1AverageDelta = 0.0001;
    const FloatM expectedDeltaF2Average = 226606; const FloatM expectedF2AverageDelta = 1;
    const FloatM expectedMaximumF1F0Delta = 120.131; const FloatM expectedMaximumF1F0DeltaDelta = 1;
    const FloatM expectedMaximumDriftRate = 0.00818786 * 1e3; const FloatM expectedMaximumDriftRateDelta = 1;
    const FloatM expectedMaximumDriftFromF0 = 0.120131 * 1e3; const FloatM expectedMaximumDriftFromF0Delta = 1;
    const FloatM expectedMaximumFn = 1008.14; const FloatM expectedMaximumFnDelta = 0.1;
    const FloatM expectedMinimumFn = -111.944; const FloatM expectedMinimumFnDelta = 0.1;
    const FloatM expectedPeakBurstPower = 10; const FloatM expectedPeakBurstPowerDelta = 0.1;
    const FloatM expectedF0Average = 388.165; const FloatM expectedF0AverageDelta = 0.1;
    const FloatM expectedMaximumDeltaF1Max = 0; const FloatM expectedMaximumDeltaF1MaxDelta = 0.0001;
    const FloatM expectedMinimumDeltaF1Max = 0; const FloatM expectedMinimumDeltaF1MaxDelta = 0.0001;
    const FloatM expectedMaximumDeltaF2Max = 226690; const FloatM expectedMaximumDeltaF2MaxDelta = 1;
    const FloatM expectedMinimumDeltaF2Max = 226523; const FloatM expectedMinimumDeltaF2MaxDelta = 1;
    const FloatM expectedDeltaF2Max99p9Pct = 226523; const FloatM expectedDeltaF2Max99p9PctDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF2Max99p9Pct = results.DemodGetDeltaF2Max99p9Pct();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Max99p9Pct, expectedDeltaF2Max99p9Pct - expectedDeltaF2Max99p9PctDelta, expectedDeltaF2Max99p9Pct + expectedDeltaF2Max99p9PctDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Max99p9Pct: "     << expectedDeltaF2Max99p9Pct    << " Result "<<  DeltaF2Max99p9Pct       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest3 Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest4()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_custom_2bursts_x0F_xAA_fs32MHz_freqOffset.urf";
    FloatS sampleRate = 32e6;

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS period = myBTWave.GetBaseBandPeriodMax();
    IntS DigN = myBTWave.bbSamples;

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 2; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 10; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 250392; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 226607; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 120.131; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0.00818785 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0.120131 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 8.18786; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -111.944; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 10; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 388.165; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 250424; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 250360; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 226607; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 226607; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest4 Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest5_1M_customer()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);
    
    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE1M_DF1_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
    FloatS period = 5e-3;
    IntS DigN = 160000;

    FloatS sampleRate = 32e6;

    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);
    
    const UnsignedS expectedNumBurstsAnalyzed = 7; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.636127; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 253515; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedPeakBurstPower = 0.71681; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedMaximumDeltaF1Max = 282944; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 222168; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedF0Average = 3739.2; const FloatS expectedF0AverageDelta = 0.1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl;
    
    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl;
    
    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest5_1M_customer Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest6_1M_customer()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE1M_DF2_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
    FloatS period = 5e-3;
    IntS DigN = 160000;

    FloatS sampleRate = 32e6;
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 7; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.630117; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 231055; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 4230.179; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 4.105959 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 6.492239 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 4636.204; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -2310.523; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.700191; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 3389.273125; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 263941.498444; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 197124.181292; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest6_1M_customer Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest1_2M()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_DF1_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
    FloatS period = 5e-3;
    IntS DigN = 160000;
    
    FloatS sampleRate = 32e6;
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    mcalc.SignalSetType(BLUETOOTH_LE_2M);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 8; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.636024; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 433338; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 0; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 0; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 0; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = 0; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.722424; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 2559.23; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 503343; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 365754; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 0; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 0; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest1_2M Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest2_2M()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_DF2_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
    FloatS period = 5e-3;
    IntS DigN = 160000;
    
    FloatS sampleRate = 32e6;
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    mcalc.SignalSetType(BLUETOOTH_LE_2M);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 7; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.629569; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 452525; const FloatS expectedF2AverageDelta = 5; //1;
    const FloatS expectedMaximumF1F0Delta = 7629.72; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 4.77452 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 10.2135 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 1; //0.1;
    const FloatS expectedMaximumFn = 7716.57; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -3119.81; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.702136; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 4958.46; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 512640; const FloatS expectedMaximumDeltaF2MaxDelta = 5; //1;
    const FloatS expectedMinimumDeltaF2Max = 387750; const FloatS expectedMinimumDeltaF2MaxDelta = 5; //1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest2_2M Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest3_2M()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_2ndSet_DF1_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
    FloatS period = 5e-3;
    IntS DigN = 160000;
    
    FloatS sampleRate = 32e6;
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    mcalc.SignalSetType(BLUETOOTH_LE_2M);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 8; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.642644; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 433209; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 0; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 0; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 0; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = 0; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.733611; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 3555.81; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 497751; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 372408; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 0; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 0; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest3_2M Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest4_2M()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_2ndSet_DF2_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
    FloatS period = 5e-3;
    IntS DigN = 160000;
    
    FloatS sampleRate = 32e6;
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    mcalc.SignalSetType(BLUETOOTH_LE_2M);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 8; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 0.640351; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 452353; const FloatS expectedF2AverageDelta = 5; //1; 
    const FloatS expectedMaximumF1F0Delta = 6847.91; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 3.82964 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 9.83578 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 1; //0.1;
    const FloatS expectedMaximumFn = 8648.48; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -2415.48; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 0.713845; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 3362.38; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 511603; const FloatS expectedMaximumDeltaF2MaxDelta = 5; //1;
    const FloatS expectedMinimumDeltaF2Max = 387551; const FloatS expectedMinimumDeltaF2MaxDelta = 5; //1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest4_2M Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest_1M_resamplerUp()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_repeat_AA_fs64MHz_WaveformStudioWorking.urf";
    FloatS sampleRate = 64e6; //demod will internally resample the 32M filter impulse response up to 64M

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);

    FloatS period = myBTWave.GetBaseBandPeriodMax();
    IntS DigN = myBTWave.bbSamples;
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.Initialize();
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 1; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 9.99; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 247705; const FloatS expectedF2AverageDelta = 5; //1; 
    const FloatS expectedMaximumF1F0Delta = 31.868828216311276; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0.0052423804399150077 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0.031868828216311276 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 1; //0.1;
    const FloatS expectedMaximumFn = 5.2423804399013563; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -26.62644777640992; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 10; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = -26.626447776409918; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 247705.63081893814; const FloatS expectedMaximumDeltaF2MaxDelta = 5; //1;
    const FloatS expectedMinimumDeltaF2Max = 247705.62819846073; const FloatS expectedMinimumDeltaF2MaxDelta = 5; //1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest_1M_resamplerUp Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest_1M_resamplerDown()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/ble_1Mbps_repeat_AA_fs8MHz_WaveformStudioWorking.urf";
    FloatS sampleRate = 8e6; //demod will internally resample the 32M filter impulse response down to 8M

    BluetoothWaveformData       myBTWave;
    myBTWave.LoadFromFile       ("ldata", fullPath);
    VSA.Math.InterleaveComplex  (myBTWave.iArray, myBTWave.qArray, BBTimeDomainWaveform);

    FloatS period = myBTWave.GetBaseBandPeriodMax();
    IntS DigN = myBTWave.bbSamples;
       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.Initialize();
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 1; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = 9.99; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 222703.56425888775; const FloatS expectedF2AverageDelta = 5; //1; 
    const FloatS expectedMaximumF1F0Delta = 124.79516946928725; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0.013199743637262146 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0.13799491310858611 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 1; //0.1;
    const FloatS expectedMaximumFn = 137.99491310655049; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = -2.035631041508168e-12; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = 10; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 137.99491310655048; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 222703.56597319513; const FloatS expectedMaximumDeltaF2MaxDelta = 5; //1;
    const FloatS expectedMinimumDeltaF2Max = 222703.56252745961; const FloatS expectedMinimumDeltaF2MaxDelta = 5; //1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest_1M_resamplerDown Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest_1M_resamplerUp_Fs96M_droppingSITES()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    FloatM1D BBTimeDomainWaveform;
    StringS fullPath = "./waveforms/measuredFromTester_BLE_1M_Fs96M_10Bursts.bin";
    FloatS sampleRate = 96e6; //demod will internally resample the 32M filter impulse response up to 64M

    IntS DigN = 928800;
    FloatS1D timeDomain(DigN+DigN);
    VSA.Math.GetFloatArray(fullPath, timeDomain);
    BBTimeDomainWaveform = timeDomain;
    // FloatM1D noDataTestM(BBTimeDomainWaveform.GetSize(), 0);
    // noDataTestM[SITE_2] = BBTimeDomainWaveform[SITE_1];
    FloatS period = 9.675e-3;


    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (BBTimeDomainWaveform.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(BBTimeDomainWaveform);
    // BBTimeDomainWaveform = whiteNoise;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
    {
        for(int i=0; i<timeDomain.GetSize(); i++)
        {
            BBTimeDomainWaveform[*siterator][i] = whiteNoise[i];
        }   
    }
    //// --- -- ////
    for(int i=0; i<timeDomain.GetSize(); i++)
    {
        BBTimeDomainWaveform[SITE_2][i] = timeDomain[i];
    } 

       
    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.Initialize();
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    UnsignedM expectedNumBurstsAnalyzed(0); expectedNumBurstsAnalyzed[SITE_2] = 10; const UnsignedM expectedNumBurstsAnalyzedDelta = 0;
    FloatM expectedAverageBurstPower(-99.999); expectedAverageBurstPower[SITE_2] = 4.976736; const FloatM expectedAverageBurstPowerDelta = 0.1;
    FloatM expectedDeltaF1Average(0); const FloatS expectedF1AverageDelta = 1;
    FloatM expectedDeltaF2Average(0); expectedDeltaF2Average[SITE_2] = 268838.1; const FloatS expectedF2AverageDelta = 5; //1; 
    FloatM expectedMaximumF1F0Delta(0); expectedMaximumF1F0Delta[SITE_2] = 191.762; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    FloatM expectedMaximumDriftRate(0); expectedMaximumDriftRate[SITE_2] = 0.1420771 * 1e3; const FloatS expectedMaximumDriftRateDelta = 0.1;
    FloatM expectedMaximumDriftFromF0(0); expectedMaximumDriftFromF0[SITE_2] = 0.191762 * 1e3; const FloatS expectedMaximumDriftFromF0Delta = 1; //0.1;
    FloatM expectedMaximumFn(0); expectedMaximumFn[SITE_2] = 106.0901; const FloatS expectedMaximumFnDelta = 1;
    FloatM expectedMinimumFn(0); expectedMinimumFn[SITE_2] = -124.6324; const FloatS expectedMinimumFnDelta = 1;
    FloatM expectedPeakBurstPower(-99.999); expectedPeakBurstPower[SITE_2] = 5.025138; const FloatS expectedPeakBurstPowerDelta = 0.1;
    FloatM expectedF0Average(0); expectedF0Average[SITE_2] = 78.9692; const FloatS expectedF0AverageDelta = 1;
    FloatM expectedMaximumDeltaF1Max(0); expectedMaximumDeltaF1Max[SITE_2] = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    FloatM expectedMinimumDeltaF1Max(0); expectedMinimumDeltaF1Max[SITE_2] = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    FloatM expectedMaximumDeltaF2Max(0); expectedMaximumDeltaF2Max[SITE_2] = 270431.5; const FloatS expectedMaximumDeltaF2MaxDelta = 5; //1;
    FloatM expectedMinimumDeltaF2Max(0); expectedMinimumDeltaF2Max[SITE_2] = 268076.6; const FloatS expectedMinimumDeltaF2MaxDelta = 5; //1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
// NumberOfBurstsAnalyzed.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
// AverageBurstPower.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
// DeltaF1Average.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
// DeltaF2Average.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
// MaximumF1F0Delta.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
// MaximumDriftRate.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
// MaximumDriftFromF0.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
// MaximumFn.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
// MinimumFn.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
// PeakBurstPower.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
// F0Average.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
// MaximumDeltaF1Max.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
// MinimumDeltaF1Max.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
// MaximumDeltaF2Max.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
// MinimumDeltaF2Max.Print();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest_1M_resamplerUp_Fs96M_droppingSITES Result " << localTMResult << std::endl;

    return(localTMResult);
}

TMResultM backgroundedBLEDemodTest_noisySITES()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //Customer waveform
    IntS DigN = 64000;
    FloatS1D timeDomain(DigN+DigN);
    FloatM1D BBTimeDomainWaveform = timeDomain;
    FloatS period = 2e-3;
    
    FloatS sampleRate = 32e6;

    //// -- Adding noise -- ////
    UnsignedS seed = 42;
    FloatS sigma = 0.001;
    FloatS1D whiteNoise (BBTimeDomainWaveform.GetSize());
    UnsignedS noiseSize = whiteNoise.GetSize(); 
    FloatS uniform1, uniform2, gauss, powr;
    srand((UnsignedS)seed);
    double *start, *end;
    whiteNoise.GetPointers(start,end);
    for(unsigned index=0; index< noiseSize; index++)
    {
        do 
        {
            uniform1 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform2 =2.0 * ((FloatS)rand()/(FloatS)RAND_MAX);
            uniform1 -= 1.0;
            uniform2 -= 1.0;
            powr = uniform1*uniform1 + uniform2*uniform2;
        } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
    }
    VSA.Math.NormalizeToPeak(BBTimeDomainWaveform);
    BBTimeDomainWaveform = BBTimeDomainWaveform + whiteNoise;
    //// --- -- ////

    FloatS frequency(2.4e9);
    FloatS level(0.0);
    PinM msrPin("RfMeasure");

    FloatS LOOffset            = -250e6;
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));

    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(sampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);

    //mcalc.DemodEnableModulationCharacteristics(true);
    //mcalc.DemodEnableDrift(true);

    mcalc.SignalSetType(BLUETOOTH_LE_2M);

    VSA.HW.MeasureSetup(msrPin, level , frequency, LOOffset, sampleRate, DigN, utpAverages, 900e6, 1e9, (LOOffset));
    VSA.HW.StartMeasure(); 

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);

    const UnsignedS expectedNumBurstsAnalyzed = 0; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatS expectedAverageBurstPower = -99.999; const FloatS expectedAverageBurstPowerDelta = 0.1;
    const FloatS expectedDeltaF1Average = 0; const FloatS expectedF1AverageDelta = 1;
    const FloatS expectedDeltaF2Average = 0; const FloatS expectedF2AverageDelta = 1;
    const FloatS expectedMaximumF1F0Delta = 0; const FloatS expectedMaximumF1F0DeltaDelta = 1;
    const FloatS expectedMaximumDriftRate = 0; const FloatS expectedMaximumDriftRateDelta = 0.1;
    const FloatS expectedMaximumDriftFromF0 = 0; const FloatS expectedMaximumDriftFromF0Delta = 0.1;
    const FloatS expectedMaximumFn = 0; const FloatS expectedMaximumFnDelta = 1;
    const FloatS expectedMinimumFn = 0; const FloatS expectedMinimumFnDelta = 1;
    const FloatS expectedPeakBurstPower = -99.999; const FloatS expectedPeakBurstPowerDelta = 0.1;
    const FloatS expectedF0Average = 0; const FloatS expectedF0AverageDelta = 1;
    const FloatS expectedMaximumDeltaF1Max = 0; const FloatS expectedMaximumDeltaF1MaxDelta = 1;
    const FloatS expectedMinimumDeltaF1Max = 0; const FloatS expectedMinimumDeltaF1MaxDelta = 1;
    const FloatS expectedMaximumDeltaF2Max = 0; const FloatS expectedMaximumDeltaF2MaxDelta = 1;
    const FloatS expectedMinimumDeltaF2Max = 0; const FloatS expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest_2M_droppingSITES Result " << localTMResult << std::endl;

    return(localTMResult);
}


TMResultM backgroundedBLEDemodTest_reusingCalcObjs()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    ///// FIRST Calc -- Run calc and retrieve results
    FloatS MeasuresampleRate = 32e6;
    StringS wavePathFromList = "./waveforms/ble_1Mbps_custom_20bursts_xAA_x0F_fs32M.urf";
    BluetoothWaveformData myBTWave2;
    myBTWave2.LoadFromFile("ldata", wavePathFromList);
    FloatS period = myBTWave2.GetBaseBandPeriodMax();
    IntS DigN = floor(period*MeasuresampleRate);
    PinM msrPin("RfMeasure");
    StringS calcName = "myCalcNamee";
    BluetoothCalc mcalc(calcName, msrPin);  
    BluetoothResults results(calcName, msrPin);
    results.SetDataTimeOut(timeoutBluetooth);
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(MeasuresampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.SignalSetType(BLUETOOTH_LE_1M);
    FloatS LOOffset            = -450e6; //Increased freq distance from digitizer IF (dc offset)
    FloatS utpAverages         (1);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    FloatS digLO               (MATH.Abs(LOOffset));
    FloatS frequency = 5.8e9;
    FloatS level(0.0);
    FloatS ifFreq = 280e6;
    MeasureFilterCombo filters(900e6, 1e9, 800e6);
    VSA.HW.MeasureSetup(msrPin, level+4, frequency, -ifFreq, MeasuresampleRate, DigN, utpAverages, filters, ifFreq);
    FloatM1D simDataM;
    VSA.Math.InterleaveComplex(myBTWave2.iArray, myBTWave2.qArray, simDataM);  
    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, simDataM);

    const UnsignedS expectedNumBurstsAnalyzed = 20; const UnsignedS expectedNumBurstsAnalyzedDelta = 0;
    const FloatM expectedAverageBurstPower = 10; const FloatM expectedAverageBurstPowerDelta = 0.1;
    const FloatM expectedDeltaF1Average = 250392; const FloatM expectedF1AverageDelta = 1;
    const FloatM expectedDeltaF2Average = 226607; const FloatM expectedF2AverageDelta = 1;
    const FloatM expectedMaximumF1F0Delta = 120.128; const FloatM expectedMaximumF1F0DeltaDelta = 1;
    const FloatM expectedMaximumDriftRate = 0.00818786 * 1e3; const FloatM expectedMaximumDriftRateDelta = 1;
    const FloatM expectedMaximumDriftFromF0 = 0.120128 * 1e3; const FloatM expectedMaximumDriftFromF0Delta = 1;
    const FloatM expectedMaximumFn = 8.18716; const FloatM expectedMaximumFnDelta = 0.1;
    const FloatM expectedMinimumFn = -111.941; const FloatM expectedMinimumFnDelta = 0.1;
    const FloatM expectedPeakBurstPower = 10; const FloatM expectedPeakBurstPowerDelta = 0.1;
    const FloatM expectedF0Average = -111.944; const FloatM expectedF0AverageDelta = 0.1;
    const FloatM expectedMaximumDeltaF1Max = 250414; const FloatM expectedMaximumDeltaF1MaxDelta = 1;
    const FloatM expectedMinimumDeltaF1Max = 250369; const FloatM expectedMinimumDeltaF1MaxDelta = 1;
    const FloatM expectedMaximumDeltaF2Max = 226607; const FloatM expectedMaximumDeltaF2MaxDelta = 1;
    const FloatM expectedMinimumDeltaF2Max = 226607; const FloatM expectedMinimumDeltaF2MaxDelta = 1;

    UnsignedM NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzed - expectedNumBurstsAnalyzedDelta, expectedNumBurstsAnalyzed + expectedNumBurstsAnalyzedDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzed    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
    FloatM AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPower - expectedAverageBurstPowerDelta, expectedAverageBurstPower + expectedAverageBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPower    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1Average - expectedF1AverageDelta, expectedDeltaF1Average + expectedF1AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1Average    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2Average - expectedF2AverageDelta, expectedDeltaF2Average + expectedF2AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2Average    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0Delta - expectedMaximumF1F0DeltaDelta, expectedMaximumF1F0Delta + expectedMaximumF1F0DeltaDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0Delta    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRate - expectedMaximumDriftRateDelta, expectedMaximumDriftRate + expectedMaximumDriftRateDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRate    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0 - expectedMaximumDriftFromF0Delta, expectedMaximumDriftFromF0 + expectedMaximumDriftFromF0Delta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFn - expectedMaximumFnDelta, expectedMaximumFn + expectedMaximumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFn    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFn - expectedMinimumFnDelta, expectedMinimumFn + expectedMinimumFnDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFn    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

    FloatM PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPower - expectedPeakBurstPowerDelta, expectedPeakBurstPower + expectedPeakBurstPowerDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPower    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

    FloatM F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0Average - expectedF0AverageDelta, expectedF0Average + expectedF0AverageDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0Average    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1Max - expectedMaximumDeltaF1MaxDelta, expectedMaximumDeltaF1Max + expectedMaximumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1Max    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1Max - expectedMinimumDeltaF1MaxDelta, expectedMinimumDeltaF1Max + expectedMinimumDeltaF1MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1Max    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

    FloatM MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2Max - expectedMaximumDeltaF2MaxDelta, expectedMaximumDeltaF2Max + expectedMaximumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2Max    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
    FloatM MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2Max - expectedMinimumDeltaF2MaxDelta, expectedMinimumDeltaF2Max + expectedMinimumDeltaF2MaxDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2Max    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    

    ///// SECOND Calc -- Run calc and retrieve results
    FloatS1D timeDomain(320000);
    VSA.Math.GetFloatArray("/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/BLE2M_2ndSet_DF2_TimeDomain_SITE_1.txt", timeDomain, Ascii);
    FloatM1D BBTimeDomainWaveform = timeDomain;
    period = 5e-3;
    DigN = 160000;    
    VSA.HW.MeasureSetup(msrPin, level+4, frequency, -ifFreq, MeasuresampleRate, DigN, utpAverages, filters, ifFreq);
      
    mcalc.DemodEnable(true); 
    mcalc.SignalSetSampleRate(MeasuresampleRate);
    mcalc.DemodSetCalcSamples(DigN);
    mcalc.DemodSetOffsetSamples(0);
    mcalc.SignalSetType(BLUETOOTH_LE_2M);

    VSA.HW.StartCalcs(mcalc, RF_DATA_RAW, BBTimeDomainWaveform);

    const UnsignedM expectedNumBurstsAnalyzedRun2 = 8; const UnsignedS expectedNumBurstsAnalyzedDeltaRun2 = 0;
    const FloatM expectedAverageBurstPowerRun2 = 0.640351; const FloatS expectedAverageBurstPowerDeltaRun2 = 0.1;
    const FloatM expectedDeltaF1AverageRun2 = 0; const FloatS expectedF1AverageDeltaRun2 = 1;
    const FloatM expectedDeltaF2AverageRun2 = 452353; const FloatS expectedF2AverageDeltaRun2 = 5; //1; 
    const FloatM expectedMaximumF1F0DeltaRun2 = 6847.91; const FloatS expectedMaximumF1F0DeltaDeltaRun2 = 1;
    const FloatM expectedMaximumDriftRateRun2 = 3.82964 * 1e3; const FloatS expectedMaximumDriftRateDeltaRun2 = 0.1;
    const FloatM expectedMaximumDriftFromF0Run2 = 9.83578 * 1e3; const FloatS expectedMaximumDriftFromF0DeltaRun2 = 1; //0.1;
    const FloatM expectedMaximumFnRun2 = 8648.48; const FloatS expectedMaximumFnDeltaRun2 = 1;
    const FloatM expectedMinimumFnRun2 = -2415.48; const FloatS expectedMinimumFnDeltaRun2 = 1;
    const FloatM expectedPeakBurstPowerRun2 = 0.713845; const FloatS expectedPeakBurstPowerDeltaRun2 = 0.1;
    const FloatM expectedF0AverageRun2 = 3362.38; const FloatS expectedF0AverageDeltaRun2 = 1;
    const FloatM expectedMaximumDeltaF1MaxRun2 = 0; const FloatS expectedMaximumDeltaF1MaxDeltaRun2 = 1;
    const FloatM expectedMinimumDeltaF1MaxRun2 = 0; const FloatS expectedMinimumDeltaF1MaxDeltaRun2 = 1;
    const FloatM expectedMaximumDeltaF2MaxRun2 = 511603; const FloatS expectedMaximumDeltaF2MaxDeltaRun2 = 5; //1;
    const FloatM expectedMinimumDeltaF2MaxRun2 = 387551; const FloatS expectedMinimumDeltaF2MaxDeltaRun2 = 5; //1;

     NumberOfBurstsAnalyzed = results.DemodGetNumBurstsAnalyzed();
    tmpTMResult |= DLOG.Value(UTL_VOID, NumberOfBurstsAnalyzed, expectedNumBurstsAnalyzedRun2 - expectedNumBurstsAnalyzedDeltaRun2, expectedNumBurstsAnalyzedRun2 + expectedNumBurstsAnalyzedDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected NumBurstsAnalyzed: "     << expectedNumBurstsAnalyzedRun2    << " Result "<<  NumberOfBurstsAnalyzed       << std::endl; tmpTMResult = TM_PASS;
        
     AverageBurstPower = results.DemodGetAverageBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, AverageBurstPower, expectedAverageBurstPowerRun2 - expectedAverageBurstPowerDeltaRun2, expectedAverageBurstPowerRun2 + expectedAverageBurstPowerDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected AverageBurstPower: "     << expectedAverageBurstPowerRun2    << " Result "<<  AverageBurstPower       << std::endl; tmpTMResult = TM_PASS;
    
     DeltaF1Average = results.DemodGetDeltaF1Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF1Average, expectedDeltaF1AverageRun2 - expectedF1AverageDeltaRun2, expectedDeltaF1AverageRun2 + expectedF1AverageDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF1Average: "     << expectedDeltaF1AverageRun2    << " Result "<<  DeltaF1Average       << std::endl; tmpTMResult = TM_PASS;

     DeltaF2Average = results.DemodGetDeltaF2Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, DeltaF2Average, expectedDeltaF2AverageRun2 - expectedF2AverageDeltaRun2, expectedDeltaF2AverageRun2 + expectedF2AverageDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected DeltaF2Average: "     << expectedDeltaF2AverageRun2    << " Result "<<  DeltaF2Average       << std::endl; tmpTMResult = TM_PASS;

     MaximumF1F0Delta = results.DemodGetMaximumF1F0Delta();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumF1F0Delta, expectedMaximumF1F0DeltaRun2 - expectedMaximumF1F0DeltaDeltaRun2, expectedMaximumF1F0DeltaRun2 + expectedMaximumF1F0DeltaDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumF1F0Delta: "     << expectedMaximumF1F0DeltaRun2    << " Result "<<  MaximumF1F0Delta       << std::endl; tmpTMResult = TM_PASS;

     MaximumDriftRate = results.DemodGetMaximumDriftRate();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftRate, expectedMaximumDriftRateRun2 - expectedMaximumDriftRateDeltaRun2, expectedMaximumDriftRateRun2 + expectedMaximumDriftRateDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftRate: "     << expectedMaximumDriftRateRun2    << " Result "<<  MaximumDriftRate       << std::endl; tmpTMResult = TM_PASS;

     MaximumDriftFromF0 = results.DemodGetMaximumDriftFromF0();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDriftFromF0, expectedMaximumDriftFromF0Run2 - expectedMaximumDriftFromF0DeltaRun2, expectedMaximumDriftFromF0Run2 + expectedMaximumDriftFromF0DeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDriftFromF0: "     << expectedMaximumDriftFromF0Run2    << " Result "<<  MaximumDriftFromF0       << std::endl; tmpTMResult = TM_PASS;
    
     MaximumFn = results.DemodGetMaximumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumFn, expectedMaximumFnRun2 - expectedMaximumFnDeltaRun2, expectedMaximumFnRun2 + expectedMaximumFnDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumFn: "     << expectedMaximumFnRun2    << " Result "<<  MaximumFn       << std::endl; tmpTMResult = TM_PASS;

     MinimumFn = results.DemodGetMinimumFn();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumFn, expectedMinimumFnRun2 - expectedMinimumFnDeltaRun2, expectedMinimumFnRun2 + expectedMinimumFnDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumFn: "     << expectedMinimumFnRun2    << " Result "<<  MinimumFn       << std::endl; tmpTMResult = TM_PASS;

     PeakBurstPower = results.DemodGetPeakBurstPower();
    tmpTMResult |= DLOG.Value(UTL_VOID, PeakBurstPower, expectedPeakBurstPowerRun2 - expectedPeakBurstPowerDeltaRun2, expectedPeakBurstPowerRun2 + expectedPeakBurstPowerDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected PeakBurstPower: "     << expectedPeakBurstPowerRun2    << " Result "<<  PeakBurstPower       << std::endl; tmpTMResult = TM_PASS;

     F0Average = results.DemodGetF0Average();
    tmpTMResult |= DLOG.Value(UTL_VOID, F0Average, expectedF0AverageRun2 - expectedF0AverageDeltaRun2, expectedF0AverageRun2 + expectedF0AverageDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected F0Average: "     << expectedF0AverageRun2    << " Result "<<  F0Average       << std::endl; tmpTMResult = TM_PASS;

     MaximumDeltaF1Max = results.DemodGetMaximumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF1Max, expectedMaximumDeltaF1MaxRun2 - expectedMaximumDeltaF1MaxDeltaRun2, expectedMaximumDeltaF1MaxRun2 + expectedMaximumDeltaF1MaxDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF1Max: "     << expectedMaximumDeltaF1MaxRun2    << " Result "<<  MaximumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;
    
     MinimumDeltaF1Max = results.DemodGetMinimumDeltaF1Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF1Max, expectedMinimumDeltaF1MaxRun2 - expectedMinimumDeltaF1MaxDeltaRun2, expectedMinimumDeltaF1MaxRun2 + expectedMinimumDeltaF1MaxDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF1Max: "     << expectedMinimumDeltaF1MaxRun2    << " Result "<<  MinimumDeltaF1Max       << std::endl; tmpTMResult = TM_PASS;

     MaximumDeltaF2Max = results.DemodGetMaximumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MaximumDeltaF2Max, expectedMaximumDeltaF2MaxRun2 - expectedMaximumDeltaF2MaxDeltaRun2, expectedMaximumDeltaF2MaxRun2 + expectedMaximumDeltaF2MaxDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MaximumDeltaF2Max: "     << expectedMaximumDeltaF2MaxRun2    << " Result "<<  MaximumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    
     MinimumDeltaF2Max = results.DemodGetMinimumDeltaF2Max();
    tmpTMResult |= DLOG.Value(UTL_VOID, MinimumDeltaF2Max, expectedMinimumDeltaF2MaxRun2 - expectedMinimumDeltaF2MaxDeltaRun2, expectedMinimumDeltaF2MaxRun2 + expectedMinimumDeltaF2MaxDeltaRun2);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected MinimumDeltaF2Max: "     << expectedMinimumDeltaF2MaxRun2    << " Result "<<  MinimumDeltaF2Max       << std::endl; tmpTMResult = TM_PASS;
    

    if (localTMResult == TM_FAIL)
        std::cout<<"backgroundedBLEDemodTest_reusingCalcObjs Result " << localTMResult << std::endl;

    return(localTMResult);
}