# include "Demod_Test_Edge.h"

TMResultM TestGSM()
{
    TMResultM    localTMResult(TM_PASS);
    FloatS1D cplx;
    VSA.Math.GetFloatArray("./waveforms/rawData/GSMDATA_26MHz_over_3_ferr_40dBNoise.bin", cplx);

    FloatM1D cplxm = cplx;


    //GsmDemodData results;
    FloatM1D results;
    FloatM1D constellation;
    VSA.GSM.GsmDemodulation(cplxm, 8.666666666666666666666e6, results,constellation, true);
        enum GSM_RESULTS_VALUES{GSM_RMS_EVM_PCT=0, GSM_RMS_PHASE_ERR_DEG, GSM_RMS_MAG_ERR_PCT, GSM_CFO_HZ, GSM_PK_PHASE_ERR_DEG};


//    results[GSM_RMS_EVM_PCT].Print();
//    results[GSM_RMS_PHASE_ERR_DEG].Print();
//    results[GSM_RMS_MAG_ERR_PCT].Print();
//    results[GSM_CFO_HZ].Print();
//    results[GSM_PK_PHASE_ERR_DEG].Print();
    
    if(MATH.Abs(results[GSM_RMS_EVM_PCT]-0.971491).AnyGreater(0.001)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail EVM"<<std::endl;    
    }
    if(MATH.Abs(results[GSM_RMS_PHASE_ERR_DEG]-0.415998).AnyGreater(0.001)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail Phase Error"<<std::endl;    
    }    
    if(MATH.Abs(results[GSM_RMS_MAG_ERR]-0.00316678).AnyGreater(0.0001)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail Mag Error"<<std::endl;    
    }   
    if(MATH.Abs(results[GSM_CFO_HZ]-1234.8).AnyGreater(0.01)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail CFO"<<std::endl;    
    }      
    if(MATH.Abs(results[GSM_PK_PHASE_ERR_DEG]-1.7765).AnyGreater(0.01)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail Pk Phase Error"<<std::endl;
    }      

    return (localTMResult);
}


TMResultM TestEDGE(EDGEWAVE waveForTest, IntS testNo)
{
    TMResultM    localTMResult(TM_NOTEST);
    FloatM       measureEvm;
    IntS         tnum(testNo);
    
    TIME.StopTimer(); // RG:
    
    EDGETest waveUnderTest;
    waveUnderTest.prepareTimeDomainWaveData(waveForTest);
    
    
    measureEvm = waveUnderTest.edgeEvm();
    ++tnum;  DLOGMOD.ValueLS(measureEvm, tnum, localTMResult);
    
    waveUnderTest.addNoise(.008, 42);
    measureEvm = waveUnderTest.edgeEvm();
    ++tnum;  DLOGMOD.ValueLS(measureEvm, tnum, localTMResult);
    
    
    FloatM1D results = waveUnderTest.edgeEvmExtended();
    
    if(results.GetSize()!=7)localTMResult|=TM_FAIL;
    if(results[EDGE_RMS_EVM_PCT]!=measureEvm)localTMResult|=TM_FAIL;   //These should be exactly the same. 
    
    
    
    if(MATH.Abs(results[EDGE_ORIGIN_OFFSET_DB]- -68.8253).AnyGreater(0.01)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail Origin Offset"<<std::endl;    
    }
    if(MATH.Abs(results[EDGE_PHASE_ERR_DEG]- 0.205529).AnyGreater(0.001)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail Phase Error"<<std::endl;        
    }
    if(MATH.Abs(results[EDGE_MAG_ERR_DB]- -56.0187 ).AnyGreater(0.01)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail Mag Error"<<std::endl;        
    }
    if(MATH.Abs(results[EDGE_IQ_MAG_IMBALANCE_DB]- 0.0025692).AnyGreater(0.0001)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail Mag Imbalance"<<std::endl;    
    }
    if(MATH.Abs(results[EDGE_EVM_95TH_PCT]- 0.57986).AnyGreater(0.001)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail EVM 95th"<<std::endl;      
    }
    if(MATH.Abs(results[EDGE_EVM_PK_PCT]- 0.85123).AnyGreater(0.001)){
        localTMResult|=TM_FAIL;
        std::cout<<"Fail EVM PEak"<<std::endl;        
    }

 
    
//     results[EDGE_RMS_EVM_PCT].Print();
//     results[EDGE_ORIGIN_OFFSET_DB].Print();
//     results[EDGE_PHASE_ERR_DEG].Print();
//     results[EDGE_MAG_ERR_DB].Print();
//     results[EDGE_IQ_MAG_IMBALANCE_DB].Print();
//     results[EDGE_EVM_95TH_PCT].Print();
//     results[EDGE_EVM_PK_PCT].Print();
    
    
return localTMResult;
   
    
}

void EDGETest::prepareTimeDomainWaveData                (EDGEWAVE edgeWave)
{
    FloatM1D     TimeDomainWaveform;
    StringS      waveForLoad;
    StringS      fullPath;
    
    fullPath = getWaveformEDGE                 (edgeWave, waveForLoad);
    myWaveform.LoadFromFile                     (waveForLoad, fullPath);
    VSA.Math.ModulateOntoCarrier                (myWaveform.iArray,myWaveform.qArray, myWaveform.bbSampleRate, myWaveform.bbSampleRate/4, TimeDomainWaveform);
    
    
    IntS waveformLength = myWaveform.refSpectrum.GetSize();
    BBTimeDomainWaveform = VSA.Math.SliceRealArray(TimeDomainWaveform, 250, waveformLength);
    
    MeasuredTimeDomainWaveform =                BBTimeDomainWaveform;
    
}

StringS EDGETest::getWaveformEDGE(EDGEWAVE edgeWave, StringS &waveformName)
{
	waveformName	= "";
	switch(edgeWave)
	{
		case (EDGE_156Symbols_OSR32_etsiFilter_pwrmask_slot0) : 								{ waveformName = "EDGE_156Symbols_OSR32_etsiFilter_pwrmask_slot0";					break; }
        
  }    
	StringS		waveformPath		("./waveforms/" + waveformName+".urf");
					waveformName	= edgeWave.GetEnumName()+CONV.FloatToString(edgeWave.GetScalarValue());
	return waveformPath;

}

FloatM EDGETest::edgeEvm()
{
// TIME.StartTimer(); // RG:
    VSA.EDGE.Evm(MeasuredTimeDomainWaveform, myWaveform, results);  
// FloatS TT = TIME.StopTimer(); // RG:
// std::cout << "EDGETest::edgeEvm Time = " << TT << std::endl; // RG:
    return results.evm;
}

FloatM1D EDGETest::edgeEvmExtended()
{
// TIME.StartTimer(); // RG:
    FloatM1D results;
    FloatM1D constellation;
    VSA.EDGE.Evm(MeasuredTimeDomainWaveform, myWaveform, results, constellation);  
// FloatS TT = TIME.StopTimer(); // RG:
// std::cout << "EDGETest::edgeEvm Time = " << TT << std::endl; // RG:
    return results;
}

IntS EDGETest::findBurst()
{
    IntS unpaddedWaveSize = myWaveform.refSpectrum.GetSize();
    IntM index;
    FloatM1D unpaddedWave;
    FloatS1D burstEvm(MeasuredTimeDomainWaveform.GetSize());
    for (IntS i = 0; i < MeasuredTimeDomainWaveform.GetSize(); ++i)
    {
    index  = i;
   
   
        unpaddedWave = VSA.Math.SliceRealArray(MeasuredTimeDomainWaveform, index, unpaddedWaveSize);
        //VSA.EDGE.Evm(myWaveform.refSpectrum, myWaveform, results);
        std::cout << "Measured Array Size is : " << unpaddedWave.GetSize() << " and ref array size is : " << myWaveform.refSpectrum.GetSize() << std::endl;
        VSA.EDGE.Evm(unpaddedWave, myWaveform, results);
        burstEvm[i] = results.evm[SITE_1];
    }
    VSAPlotter::PLOT.BasicLine("burstevm", "EVM", "evmTag", burstEvm);
   
    return 0;
}



FloatM1D runEdgeSWORFS(const StringS &wavePath, IntS numUtps, BoolS isComplexBaseband, BoolS isCaptureFromTester){
    //If numUtps = 0 it computes SWORFS over the entire time domain
    if(numUtps == 0)
        numUtps = 1;

    FloatS sampleRate = 26e6/3.0;
    FloatS1D iqarray;
    FloatM1D results;

    if(isComplexBaseband){
        //Data is complex at baseband and is in a *.URF file, bring it to IF at 2.1666666666666666666666666666667M
        RfModulation::RfWaveformInfo waveData("waveName");
        waveData.LoadWaveform(wavePath);
        FloatM1D           ia = waveData.GetIArray();
        FloatM1D           qa = waveData.GetQArray();
        sampleRate         = waveData.GetSampleRate();
        FloatM1D TimeDomainWaveform;
        VSA.Math.ModulateOntoCarrier(ia,qa, sampleRate, sampleRate/4, TimeDomainWaveform); //adding IF
        iqarray = TimeDomainWaveform[SITE_1];
    
    }else{
        
        VSA.Math.GetFloatArray(wavePath, iqarray);
        
        if(isCaptureFromTester){
            //Capture from a tester, uses real data only (similar to GSM/EDGE EVM calc)
            FloatS1D timeDomainReal(iqarray.GetSize() / 2);
            VP.Pick(iqarray, 0, 2, timeDomainReal, 0, 1, timeDomainReal.GetSize());
            iqarray = timeDomainReal;
        }

    }
        
    int utpSize = iqarray.GetSize()/numUtps;
    FloatS1D iqarrayUtp(utpSize);

    IntS numFreq = 7;
    results.Resize(numFreq * numUtps);

    for(int i=0; i<numUtps; i++){
        //Building input array from input capture
        for(int j=0; j<utpSize; j++){
            iqarrayUtp[j] = iqarray[(i*utpSize)+j];
        }

        FloatM1D dataFromFile = iqarrayUtp;
        FloatM1D sworfsResults;
        VSA.EDGE.Sworfs(dataFromFile, sampleRate, sworfsResults);

        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator){
            for(int j=0; j<numFreq; j++){
                results[*siterator][(i*numFreq) + j] = sworfsResults[*siterator][j];
            }
        }
    }
    return(results);
}


TMResultM checkSworfsResultsUnit(const StringS &wavePath, IntS numUtp, FloatS resultValue, FloatS expectedValue, FloatS deltaValue, IntS freqOffIndex, IntS utpId){
    TMResultM    localTMResult(TM_PASS);
    TMResultM    tempTMResult(TM_PASS);

    tempTMResult = DLOG.Value(UTL_VOID, resultValue,  expectedValue - deltaValue, expectedValue + deltaValue);
    if(tempTMResult == TM_FAIL) std::cout<<"TestEdgeSWORFS FAILED! Wavepath: "<<wavePath<<" UTP: "<<numUtp<<" UTP ID: "<<utpId<<" Frequency offset "<<freqOffIndex<<" expected: "<<expectedValue<<" result: "<<resultValue<<std::endl;
    localTMResult |= tempTMResult;

    return(localTMResult);
}
TMResultM checkSworfsResults(const StringS &wavePath, IntS numUtp, const FloatM1D &results, const FloatS1D &expectedValueArray, FloatS deltaValue, IntS utpId, IntS numFreq){
    TMResultM    localTMResult(TM_PASS);
    
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator){
        for(int i=0; i<numFreq; i++){
            localTMResult |= checkSworfsResultsUnit(wavePath, numUtp, results[*siterator][(utpId * numFreq) + i], expectedValueArray[i], deltaValue, i, utpId);
        }
    }

    return(localTMResult);
}
TMResultM TestEdgeSWORFS(){
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tempTMResult(TM_PASS);
    FloatM1D results;
    FloatM1D resultsSliced;
    FloatS1D expectedValueArray(7);
    IntS numUtp;
    IntS utpId;
    IntS numFreq;
    FloatS deltaValue = 0.1;
    BoolS isComplexBaseband = false;
    BoolS isCaptureFromTester = false;

    // The following results have been taken from the Cadence file (verifyCCC.tp) using REAL data capture from tester
    StringS wavePath = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/rawData/SWORFS_capture_data_64k.bin";

    //Full data - checking results for all data in waveform (all bursts)
    numUtp = 0;
    results = runEdgeSWORFS(wavePath, numUtp, isComplexBaseband, isCaptureFromTester);
    numFreq = results.GetSize();
    // dBc results with 0dBc reference (subtracts expectedValueArray[3] 0Hz from expectedValueArray)
    // expectedValueArrayRef = [-59.48,  -52.94,   -35.13,   0.00,    -35.28,   -54.31,   -61.39]; 
    expectedValueArray[0] = -52.118;
    expectedValueArray[1] = -45.5746;
    expectedValueArray[2] = -27.7648;
    expectedValueArray[3] =   7.36181;
    expectedValueArray[4] = -27.9139;
    expectedValueArray[5] = -46.9462;
    expectedValueArray[6] = -54.032;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, numUtp, numFreq);

    //running 8 utps calc only once
    numUtp = 8;
    results = runEdgeSWORFS(wavePath, numUtp, isComplexBaseband, isCaptureFromTester);
    numFreq = results.GetSize()/numUtp;

    //Checking results for each of the 8 UTP averages above (each UTP here is one burst in the time domain)
    utpId = 0;
    expectedValueArray[0] = -55.89;
    expectedValueArray[1] = -48.23;
    expectedValueArray[2] = -27.82;
    expectedValueArray[3] =   7.34;
    expectedValueArray[4] = -28.06;
    expectedValueArray[5] = -49.65;
    expectedValueArray[6] = -56.42;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);
    
    utpId = 1;
    expectedValueArray[0] = -51.80;
    expectedValueArray[1] = -45.60;
    expectedValueArray[2] = -27.99;
    expectedValueArray[3] = 7.36;
    expectedValueArray[4] = -27.90;
    expectedValueArray[5] = -48.27;
    expectedValueArray[6] = -57.49;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 2;
    expectedValueArray[0] = -56.45;
    expectedValueArray[1] = -48.71;
    expectedValueArray[2] = -27.85;
    expectedValueArray[3] = 7.35;
    expectedValueArray[4] = -28.16;
    expectedValueArray[5] = -48.40;
    expectedValueArray[6] = -53.74;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 3;
    expectedValueArray[0] = -55.28;
    expectedValueArray[1] = -46.54;
    expectedValueArray[2] = -27.91;
    expectedValueArray[3] = 7.35;
    expectedValueArray[4] = -28.11;
    expectedValueArray[5] = -47.74;
    expectedValueArray[6] = -55.62;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 4;
    expectedValueArray[0] = -55.57;
    expectedValueArray[1] = -48.24;
    expectedValueArray[2] = -27.89;
    expectedValueArray[3] = 7.35;
    expectedValueArray[4] = -28.13;
    expectedValueArray[5] = -50.12;
    expectedValueArray[6] = -54.92;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 5;
    expectedValueArray[0] = -56.24;
    expectedValueArray[1] = -47.99;
    expectedValueArray[2] = -27.89;
    expectedValueArray[3] = 7.35;
    expectedValueArray[4] = -28.15;
    expectedValueArray[5] = -47.32;
    expectedValueArray[6] = -54.06;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 6;
    expectedValueArray[0] = -53.04;
    expectedValueArray[1] = -47.80;
    expectedValueArray[2] = -27.68;
    expectedValueArray[3] = 7.36;
    expectedValueArray[4] = -28.08;
    expectedValueArray[5] = -49.20;
    expectedValueArray[6] = -54.77;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 7;
    expectedValueArray[0] = -53.41;
    expectedValueArray[1] = -46.39;
    expectedValueArray[2] = -27.68;
    expectedValueArray[3] = 7.35;
    expectedValueArray[4] = -28.14;
    expectedValueArray[5] = -46.80;
    expectedValueArray[6] = -56.30;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);
    

    // The following results have been taken from Lennys own Cadence program using REAL data capture from tester
    wavePath = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/rawData/SWORFS_for_James_sworfs_824_8utps64k_103006.bin";

    //Full data - checking results for all data in waveform (all bursts)
    numUtp = 0;
    results = runEdgeSWORFS(wavePath, numUtp, isComplexBaseband, isCaptureFromTester);
    numFreq = results.GetSize();
    expectedValueArray[0] = -53.4758;  // --- -47.7356
    expectedValueArray[1] = -52.3215;  // --- -46.5813
    expectedValueArray[2] = -39.4332;  // --- -33.693
    expectedValueArray[3] =  -5.74018; // --- 0
    expectedValueArray[4] = -39.9262;  // --- -34.186
    expectedValueArray[5] = -52.57  ;  // --- -46.8299
    expectedValueArray[6] = -54.619 ;  // --- -48.8788
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, numUtp, numFreq);

    //running 8 utps calc only once
    numUtp = 8;
    results = runEdgeSWORFS(wavePath, numUtp, isComplexBaseband, isCaptureFromTester);
    numFreq = results.GetSize()/numUtp;

    //Checking results for each of the 8 UTP averages above (each UTP here is one burst in the time domain)
    utpId = 0;
    expectedValueArray[0] = -58.5936; // --- -52.831
    expectedValueArray[1] = -55.0716; // --- -49.309
    expectedValueArray[2] = -40.2735; // --- -34.511
    expectedValueArray[3] = -5.76257; // --- 0
    expectedValueArray[4] = -40.3584; // --- -34.5958
    expectedValueArray[5] = -58.3976; // --- -52.6351
    expectedValueArray[6] = -57.7768; // --- -52.0142
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 1;
    expectedValueArray[0] = -59.1155; // --- -53.3662
    expectedValueArray[1] = -56.0014; // --- -50.252
    expectedValueArray[2] = -39.8342; // --- -34.0848
    expectedValueArray[3] = -5.74937; // --- 0
    expectedValueArray[4] = -39.9974; // --- -34.248
    expectedValueArray[5] = -53.1325; // --- -47.3831
    expectedValueArray[6] = -54.603 ; //--- -48.8536
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 2;
    expectedValueArray[0] = -53.4641; // --- -47.7118
    expectedValueArray[1] = -53.4466; // --- -47.6944
    expectedValueArray[2] = -40.0199; // --- -34.2676
    expectedValueArray[3] = -5.75226; // --- 0
    expectedValueArray[4] = -39.9479; // --- -34.1957
    expectedValueArray[5] = -56.2789; // --- -50.5266
    expectedValueArray[6] = -57.941 ; //--- -52.1888
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 3;
    expectedValueArray[0] = -56.5966; // --- -50.8498
    expectedValueArray[1] = -57.7133; // --- -51.9665
    expectedValueArray[2] = -40.5285; // --- -34.7817
    expectedValueArray[3] = -5.74676; // --- 0
    expectedValueArray[4] = -40.2743; // --- -34.5276
    expectedValueArray[5] = -53.5284; // --- -47.7817
    expectedValueArray[6] = -58.9832; // --- -53.2364
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 4;
    expectedValueArray[0] = -57.5412; // --- -51.8015
    expectedValueArray[1] = -52.7678; // --- -47.0281
    expectedValueArray[2] = -39.7676; // --- -34.0278
    expectedValueArray[3] = -5.73973; // --- 0
    expectedValueArray[4] = -39.9162; // --- -34.1765
    expectedValueArray[5] = -53.1537; // --- -47.414
    expectedValueArray[6] = -57.9909; // --- -52.2512
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 5;
    expectedValueArray[0] = -57.5643; // --- -51.8231
    expectedValueArray[1] = -52.2525; // --- -46.5112
    expectedValueArray[2] = -40.3244; // --- -34.5831
    expectedValueArray[3] = -5.74123; // --- 0
    expectedValueArray[4] = -40.5194; // --- -34.7781
    expectedValueArray[5] = -54.0817; // --- -48.3405
    expectedValueArray[6] = -56.814 ; //--- -51.0728
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 6;
    expectedValueArray[0] = -56.9128; // --- -51.1608
    expectedValueArray[1] = -56.9313; // --- -51.1793
    expectedValueArray[2] = -39.8016; // --- -34.0495
    expectedValueArray[3] = -5.75205; // --- 0
    expectedValueArray[4] = -40.3771; // --- -34.625
    expectedValueArray[5] = -52.8187; // --- -47.0666
    expectedValueArray[6] = -56.445 ; //--- -50.6929
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);

    utpId = 7;
    expectedValueArray[0] = -58.8823; // --- -53.1299
    expectedValueArray[1] = -55.1731; // --- -49.4206
    expectedValueArray[2] = -39.4051; // --- -33.6526
    expectedValueArray[3] = -5.75248; // --- 0
    expectedValueArray[4] = -40.5724; // --- -34.8199
    expectedValueArray[5] = -54.1849; // --- -48.4324
    expectedValueArray[6] = -58.5707; // --- -52.8182
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, utpId, numFreq);



    //// --- Using complex baseband URF files of converted waveforms from tests above (real waveforms at IF = 2.1666666666666666666666666666667M) --- ////

    wavePath = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/SWORFS_capture_data_64k_COMPLEX.urf";
    //Full data 
    numUtp = 0;
    results = runEdgeSWORFS(wavePath, numUtp, true, isCaptureFromTester);
    numFreq = results.GetSize();
    
    // The following results have been taken from the Cadence file (verifyCCC.tp)  [same values from tests above!!!!]
    // dBc results with 0dBc reference (subtracts expectedValueArray[3] 0Hz from expectedValueArray)
    expectedValueArray[0] = -59.48;
    expectedValueArray[1] = -52.94;
    expectedValueArray[2] = -35.13;
    expectedValueArray[3] = 0.00;
    expectedValueArray[4] = -35.28;
    expectedValueArray[5] = -54.31;
    expectedValueArray[6] = -61.39;
    //When using URF files, bring measurement results to [dBc] before checking against expected results
    IntS refID = (numFreq & 1) ? (numFreq-1)/2 : numFreq/2;
    FloatS tempVal;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator){
        tempVal = results[*siterator][refID];
        for(int i=0; i<numFreq; i++){
            results[*siterator][i] -= tempVal;
        }
    }
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, numUtp, numFreq);


    wavePath = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/SWORFS_for_James_sworfs_824_8utps64k_103006_COMPLEX.urf";
    //Full data 
    numUtp = 0;
    results = runEdgeSWORFS(wavePath, numUtp, true, isCaptureFromTester);
    numFreq = results.GetSize();
    // The following results have been taken from Lennys own Cadence program [same values from tests above!!!!]
    // dBc results with 0dBc reference (subtracts expectedValueArray[3] 0Hz from expectedValueArray)
    expectedValueArray[0] = -47.7356;
    expectedValueArray[1] = -46.5813;
    expectedValueArray[2] = -33.693;
    expectedValueArray[3] = 0.00;
    expectedValueArray[4] = -34.186;
    expectedValueArray[5] = -46.8299;
    expectedValueArray[6] = -48.8788;
    //When using URF files, bring measurement results to [dBc] before checking against expected results
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator){
        tempVal = results[*siterator][refID];
        for(int i=0; i<numFreq; i++){
            results[*siterator][i] -= tempVal;
        }
    }
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, numUtp, numFreq);


    //Emulating COMPLEX capture from tester
    // This unit test receives the complex data capture from the tester and uses only the real part of the capture (similar to GSM/EDGE)
    //Full data 
    wavePath = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/rawData/testerMeasSworfs_SWORFS_capture_data_64k_COMPLEX_URF.bin";
    numUtp = 0;
    results = runEdgeSWORFS(wavePath, numUtp, isComplexBaseband, true);
    expectedValueArray[0] = -59.6692;
    expectedValueArray[1] = -53.0415;
    expectedValueArray[2] = -35.9041;
    expectedValueArray[3] = 0.0100338;
    expectedValueArray[4] = -36.6393;
    expectedValueArray[5] = -54.2525;
    expectedValueArray[6] = -61.3844;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, numUtp, numFreq);

    //Emulating COMPLEX capture from tester
    // This unit test receives the complex data capture from the tester and uses only the real part of the capture (similar to GSM/EDGE)
    //Full data 
    wavePath = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/rawData/testerMeasSworfs_SWORFS_for_James_sworfs_824_8utps64k_103006_COMPLEX_URF.bin";
    results = runEdgeSWORFS(wavePath, numUtp, isComplexBaseband, true);
    expectedValueArray[0] = -47.9399;
    expectedValueArray[1] = -46.6425;
    expectedValueArray[2] = -34.3754;
    expectedValueArray[3] = -0.0958944;
    expectedValueArray[4] = -35.4315;
    expectedValueArray[5] = -47.1465;
    expectedValueArray[6] = -48.9653;
    localTMResult |= checkSworfsResults(wavePath, numUtp, results, expectedValueArray, deltaValue, numUtp, numFreq);
    
    return(localTMResult);
}