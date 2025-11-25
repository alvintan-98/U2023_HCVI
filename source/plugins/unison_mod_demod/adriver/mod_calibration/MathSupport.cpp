#include "MathSupport.h"
#include <UTL_ModDemod.h>


namespace UTL {
    namespace APPS {


namespace CAL_ALGORITHM
{
    complex_span GetSpan(FloatS1D &UnisonArray)
    {
        double *start;
        double *end;
        UnisonArray.GetPointers(start, end);
        return complex_span(reinterpret_cast<std::complex<double>*>(start), UnisonArray.GetSize()/2);
    }
    
    complex_span GetSpan(FloatS1DRef UnisonArray)
    {
        double *start;
        double *end;
        UnisonArray.GetPointers(start, end);
        return complex_span(reinterpret_cast<std::complex<double>*>(start), UnisonArray.GetSize()/2);
    }


    FloatM CalcTimeDomainErrorGeneric (FloatM1D &inWave , FloatM1D &refWave , FloatM1D &errWave , SignalInfo info)
    {

        FloatM1D cap = inWave;

        double bandwidth = info.OccupiedBandwidth();
        double centroid = info.StartFreqOccupied() + (info.StopFreqOccupied() - info.StartFreqOccupied())/2.0;
        double samRate = info.SampleRate();
         
        for(SiteIter siterator=ActiveSites.Begin();!siterator.End();++siterator)
        {
            complex_span capture = GetSpan(cap[*siterator]);
            complex_span reference = GetSpan(refWave[*siterator]);
            complex_span errorWave = GetSpan(errWave[*siterator]);
            
             SignalRef capSig(capture);
             SignalRef refSig(reference);
            
            CalcTimeDomainError(capSig, refSig, errorWave, samRate, bandwidth, centroid);
        }
        
        FloatM residualError = MATH.Sqrt ( MATH.SumOfSquares ( errWave ) / MATH.SumOfSquares ( refWave ) );
        return(residualError);
    } 
    
    void DpdAlignSignal (FloatM1D &inWave , FloatM1D &refWave,  double sampleRate, double bandwidth)
    {

        FloatM1D cap = inWave;

        
        double centroid = 0.0;
        double samRate = sampleRate;
         
        for(SiteIter siterator=ActiveSites.Begin();!siterator.End();++siterator)
        {
            complex_span capture = GetSpan(inWave[*siterator]);
            complex_span reference = GetSpan(refWave[*siterator]);
            
             SignalRef capSig(capture);
             SignalRef refSig(reference);
            
            DpdSignalAlignment(capSig, refSig, samRate, bandwidth, centroid);
        }

    } 

          
     
   
    IntS Rotate ( int shift , FloatS1D &inAry )
    {
        int arySz;
        arySz = inAry.GetSize ();
        while ( shift < 0 ) shift += arySz ;
        while ( shift >= arySz ) shift -= arySz;
        if ( shift == 0 )
            return ( 0 );
        FloatS1D scratchAry ( arySz );
        if ( arySz == 0 )
            arySz =0;
        VP.Pick ( inAry , shift , 1 , scratchAry , 0 , 1 , arySz - shift );
        VP.Pick ( inAry , 0 , 1 , scratchAry , arySz - shift , 1 , shift );
        inAry = scratchAry;
        return ( IntS ( arySz ) );
    }
    
    IntS  Rotate ( int shift , FloatM1D &inAry )
    {

        int arySz;
        arySz = inAry.GetSize ();
        if ( shift % arySz == 0 )
            return ( IntS ( arySz ) );

        while ( shift < 0 ) shift += arySz ;
        while ( shift >= arySz ) shift -= arySz;
        FloatM1D scratchAry ( arySz );
        VP.Pick ( inAry , shift , 1 , scratchAry , 0 , 1 , arySz - shift );
        VP.Pick ( inAry , 0 , 1 , scratchAry , arySz - shift , 1 , shift );
        inAry = scratchAry;
        return ( IntS ( arySz ) );
    }


    FloatS FindSignalBandEdges ( FloatS1D inWave , FloatS srcSampleRate , FloatS &highEdge , FloatS &lowEdge )
    {
        double refSpectrumSliceLevel;
        int activeLow , activeHi , i;
        IntS arySz = inWave.GetSize ( );
        IntS spectrumSz = arySz / 2;

        const double timeSliceDuration = 4e-6;

        FloatS1D envelope;
        VSA.Math.Envelope(inWave, envelope);
        
        //find average power
        auto averagePower = MATH.Average(envelope);
        double powerDetectorThreshold = averagePower/2.0;    
        
        //resize envelope to multiple of integration period
        auto integrationSamples = MATH.Round(timeSliceDuration*srcSampleRate);
        auto blocks = floor(envelope.GetSize()/integrationSamples);
                
        envelope.Resize(blocks*integrationSamples);
        
        double blockObwOld = 0;
        double blockObwNew = 0;
        double blockObwAvg = 0;
        int index = 0;
        FloatS1D inputSlice(integrationSamples+integrationSamples);
        FloatS1D refSpectrumSlice(integrationSamples+integrationSamples);
        FloatS1D refSpectrumMagBlock (integrationSamples );
        FloatS highEdgeOld = 0;
        FloatS lowEdgeOld = 0;
        FloatS maxObwDetected = 0;
        FloatS maxObwLowEdge = 0;
        FloatS maxObwHighEdge = 0;
        const double ff = srcSampleRate / integrationSamples;
        double sigPower = 0;
        for(int j=0; j<blocks; j++)
        {
            //burst detector -- find average power of each block
            sigPower = MATH.Average(envelope.Slice(j*integrationSamples, j*integrationSamples + integrationSamples-1));
            //bail out if there is not enough power on the block
            if(sigPower < powerDetectorThreshold)
                continue;
            
            //compute block OBW
            index = j*(integrationSamples+integrationSamples);
            
            VP.Pick(inWave, index, 1, inputSlice, 0, 1, integrationSamples+integrationSamples );
            refSpectrumSlice = MATH.ComplexFFT ( inputSlice );
            refSpectrumSlice = CONV.CartesianToPolar ( refSpectrumSlice );

            VP.Pick ( refSpectrumSlice , 0 , 2 , refSpectrumMagBlock , 0 , 1 , integrationSamples );
            Rotate ( integrationSamples / 2 , refSpectrumMagBlock );

            double refSpectrumSliceLevelNew = 0.31 * MATH.Max ( refSpectrumMagBlock ); 
            if(refSpectrumSliceLevelNew == 0) //protect against different sample values in RfConfig and burst+non-active portion
                continue;
            
            double *ptr_refSpectrumMag;
            double *zGarbage;
            double newBw = 0;
            refSpectrumMagBlock.GetPointers ( ptr_refSpectrumMag , zGarbage );
            for ( i = 0 ; i < integrationSamples ; ++i )
                if ( ptr_refSpectrumMag [ i ] > refSpectrumSliceLevelNew )
                    break;
            activeLow = i;
            for ( i = integrationSamples - 1  ; i > 0 ; --i )
                if ( ptr_refSpectrumMag [ i ] > refSpectrumSliceLevelNew )
                    break;
            activeHi = i;

            if ( activeLow < activeHi )
            {
                lowEdgeOld = lowEdge;
                highEdgeOld = highEdge;
                
                lowEdge = ff * ( activeLow - integrationSamples / 2 );
                highEdge = ff * ( activeHi - integrationSamples / 2 );
                newBw = ( ( ff * ( activeHi - activeLow ) ) );

                //max obw detection
                if(newBw > maxObwDetected)
                {
                    maxObwDetected = newBw;
                    maxObwLowEdge = lowEdge;
                    maxObwHighEdge = highEdge;
                }
            }
        }
        lowEdge = maxObwLowEdge;
        highEdge = maxObwHighEdge;
        return ( maxObwDetected );
    }

      
    UnsignedS FindGoodFftSize(const UnsignedS &inputSize, const UnsignedS &ModuloRestriction)
    {
        if(ModuloRestriction == 0){
            return VSA.Math.FindFftSize(inputSize);
        }

        //keeping this in here until bug is fixed in VSA.Math.IsGoodFftSize
        auto isGoodFftSize = [](const UnsignedS &value) {
            unsigned i;
            unsigned thenumber = value;

            if (VSA.Math.IsPowerOfTwo(value))
                return (true);

            std::vector<unsigned> factorz;
            for (i = 2; i <= thenumber; i++)
            {
                if ((thenumber % i) == 0)
                {
                    // i
                    if ((i != 2) && (i != 3) && (i != 5))
                        return (false);
                    thenumber /= i;
                    if (thenumber == 1)
                        break;
                    i = 1;
                }
            }
            return (true);
        };
        
        unsigned goodSize = inputSize;
        unsigned remainder = goodSize % ModuloRestriction;
        if(remainder != 0){
            goodSize += (ModuloRestriction - remainder);
        }
        
        
        if(isGoodFftSize(goodSize)){
            return goodSize;
        }
        
        for(int i = 0; i < goodSize/2; ++i){
        
            goodSize += ModuloRestriction;
        
            if(isGoodFftSize(goodSize)){
                return goodSize;
            }
        }
        
        std::cout << "Error: No Good FFT size found. " << std::endl;
        return inputSize;
    }
    
    FloatS FindMeasureSampleRate(const FloatS &Occupiedbandwidth, const FloatS &SourceSampleRate, const UnsignedS &SourceSamples)
    {
        FloatS period = SourceSamples / SourceSampleRate;
    
        FloatS msrSamples = Occupiedbandwidth*1.25 * period;
        UnsignedS samples = VSA.Math.FindFftSize(msrSamples);
        return samples/period;
    }
    
    FloatS FindMeasureSampleRate(const FloatS &LowEdge, const FloatS &HighEdge, const FloatS &SourceSampleRate, const UnsignedS &SourceSamples)
    {
        FloatS period = SourceSamples / SourceSampleRate;
        
        FloatS lowerHalfBw = MATH.Abs(LowEdge);
        FloatS upperHalfBw  =MATH.Abs(HighEdge);
        FloatS totalBandwidth = (lowerHalfBw > upperHalfBw ? lowerHalfBw*2 : upperHalfBw*2);
        
        FloatS msrSamples = totalBandwidth*2 * period;
        if (totalBandwidth > 160e6)
        {
            msrSamples = totalBandwidth * 1.25 * period;
        }
        UnsignedS samples = VSA.Math.FindFftSize(ceil(msrSamples));
        return samples/period;
    }
    
    FloatM1D IncreaseBandwidthCplx(const FloatM1D &ComplexCapture, const UnsignedS &NumSamplesNew)
    {
        FloatM1D oldSpectrum = MATH.ComplexFFT ( ComplexCapture );
        UnsignedS oldSize = oldSpectrum.GetSize();
        FloatM1D largeSpectrum(NumSamplesNew, 0);
        
        //if the source sample rate is larger than the measure we want to add 0 bins,
        // if the source sample rate is smaller than the measure we want to cut some bins
        //usually the source sample rate should be larger
        UnsignedS occupiedSize = (NumSamplesNew > oldSize) ? oldSize : NumSamplesNew;
        
        VP.Pick ( oldSpectrum , 0 , 1 , largeSpectrum , 0 , 1 , occupiedSize / 2 );
        VP.Pick ( oldSpectrum , oldSize - occupiedSize / 2 , 1 , largeSpectrum , NumSamplesNew - occupiedSize / 2 , 1 , occupiedSize / 2 );
        
        return MATH.InverseComplexFFT ( largeSpectrum ); //Sticky nan error here.
    }
    
    
    FloatM1D WaveCompressor::CompressWaveform(FloatM1D &ComplexArray, const FloatS SampleRate)
    {
        bool debugCompression = false;
        //compute envelope
        FloatS1D envelope;
        VSA.Math.Envelope(ComplexArray[*ActiveSites.Begin()], envelope);
        
        //find average power
        auto averagePower = MATH.Average(envelope);        
        
        //resize envelope to multiple of integration period
        auto integrationSamples = MATH.Round(m_integrationPeriod*SampleRate);
        auto blocks = floor(envelope.GetSize()/integrationSamples);
        
        auto remainder = envelope.GetSize() - blocks*integrationSamples;
            
        envelope.Resize(blocks*integrationSamples);
        
        if(debugCompression)
            std::cout << "Full Size = " << (blocks*integrationSamples + remainder)*2 << std::endl;
        
        //find average power of each block
        for(unsigned i = 0; i<blocks; ++i)
        {
            FloatS sigPower = MATH.Average(envelope.Slice(i*integrationSamples, i*integrationSamples + integrationSamples-1));
            m_blocks.push_back(sigPower);
        }
        
        
        if(debugCompression)
            VSAPlotter::PLOT.BasicLine("Power slots", "power", "tag", m_blocks);
       
        
        unsigned start(0), stop(0);
        auto isData = [&averagePower](const FloatS& block) {
            if(block < averagePower/2)
                return false;
            else
                return true;
        };
        
         //create list of bursts based on start and stop slots
        bool previousData = isData(m_blocks[0]);
        
        for(int i = 0; i < m_blocks.size(); ++i){
            bool data = isData(m_blocks[i]);
            
            if(previousData != data){
                //add some extra blocks to data bursts to make sure we get the whole thing
                if( i+2 < m_blocks.size() && previousData){
                    i += 2;
                }
                //guard for thermal effects
                if( i+50 < m_blocks.size() && previousData){
                    i += 50;
                }
             
                stop = i;
                //cut the zero burst early to make sure we get the whole next burst
                unsigned guardSize = 160;
                if(i > guardSize && !previousData){
                    stop -= guardSize;
                }
                m_data.push_back(Burst(start*unsigned(integrationSamples)*2, stop*unsigned(integrationSamples)*2, previousData));
                
                //if we cut the zero burst off early we need to adjust the start of the next burst
                if(i > guardSize && !previousData)
                    start = i-guardSize;
                else 
                    start = i;
            }
            
            previousData = data;
        }
        //create last burst
        stop = m_blocks.size();
        
        // this is to make sure that we don't cut off the last bit if there is zero padding that is less than 2 blocks
        if( (stop - start) < 3){
            previousData = true;
        }
        m_data.push_back(Burst(start*unsigned(integrationSamples)*2, (stop*unsigned(integrationSamples)+remainder)*2, previousData));
        
        if(debugCompression) {
            for(auto burst : m_data){
                std::cout << "Burst: Start = " << burst.GetStartSample() 
                          << " Stop = " << burst.GetStopSample() 
                          << " Data = " << burst.IsData() 
                          << " Size = " << burst.GetStopSample() - burst.GetStartSample() << std::endl;
            }
        }
            
        unsigned waveSizeComplex = 0;
        for(auto burst : m_data){
            if(burst.IsData())
                waveSizeComplex += (burst.GetStopSample() - burst.GetStartSample());
        }
        
        FloatM1D smallWaveform(waveSizeComplex);
        UnsignedS marker = 0;
        for(auto burst : m_data){
            if(burst.IsData()){
                VP.Pick(ComplexArray, burst.GetStartSample(), 1, smallWaveform, marker, 1, burst.GetStopSample() - burst.GetStartSample()); 
                marker = marker + burst.GetStopSample() - burst.GetStartSample();
            }
        }
        
        if(debugCompression)
            VSAPlotter::PLOT.BasicLine("Compressed Waveform", "Time Domain Padding Removed", "tag", smallWaveform);
        
        return smallWaveform;
    }
    
    FloatM1D WaveCompressor::DecompressWaveform(const FloatM1D &ComplexArray, const FloatS SampleRate)
    {
        unsigned waveSizeComplex = 0;
        for(auto burst : m_data){
           waveSizeComplex += (burst.GetStopSample() - burst.GetStartSample());
        }
        
        FloatM1D fullWaveform(waveSizeComplex);
        UnsignedS marker = 0;
        for(auto burst : m_data){
            if(burst.IsData()){
                VP.Pick(ComplexArray, marker, 1, fullWaveform, burst.GetStartSample(), 1, burst.GetStopSample() - burst.GetStartSample()); 
                marker = marker + burst.GetStopSample() - burst.GetStartSample();
            }
        }
       
        return fullWaveform;
    }

 
    FloatM findDelaySamplesAndAlign(FloatM1D &refWave, FloatM1D &inWave, FloatM1D &waveAligned){
        FloatM estimatedDelay = 0;
        for(SiteIter siterator=ActiveSites.Begin();!siterator.End();++siterator){
            
            complex_span reference = GetSpan(refWave[*siterator]);
            complex_span capture = GetSpan(inWave[*siterator]);
            complex_span waveAlignedSpan = GetSpan(waveAligned[*siterator]);
            
            SignalRef refSig(reference);
            SignalRef capSig(capture);
            SignalRef waveAlignedSig(waveAlignedSpan);
            
            estimatedDelay[*siterator] = findDelaySamplesAndAlign(refSig, capSig, waveAlignedSig);
        }
        return(estimatedDelay);
    }  

    void correctSignalUsingDelaySLICED(FloatM1D &refWave, FloatM1D &inWave, double sampleRate, double bandwidth, FloatM1D &inWaveFull, FloatM1D &refFull){
        double centroid = 0.0;         
        for(SiteIter siterator=ActiveSites.Begin();!siterator.End();++siterator){
            complex_span capture = GetSpan(inWave[*siterator]);
            complex_span reference = GetSpan(refWave[*siterator]);
            complex_span captureFull = GetSpan(inWaveFull[*siterator]);
            complex_span referenceFull = GetSpan(refFull[*siterator]);
            
            SignalRef capSig(capture);
            SignalRef refSig(reference);
            SignalRef capFull(captureFull);
            SignalRef refFullSif(referenceFull);
            
            correctSignalUsingDelaySLICED(refSig, capSig, sampleRate, bandwidth, centroid, capFull, refFullSif);
        }
    }
    
};
    }; //APPS
}; //UTL