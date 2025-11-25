#include "CoreAlgorithm.h"
#include <Unison.h>
#include <UTL_ModDemod.h>

#include "MathSupport.h"
#include "CalAlgo.h"
#include "Logger.h"

#include "IqModCalibration.h"

namespace UTL {
    namespace APPS {
    


CoreAlgorithm::CoreAlgorithm()
{
}

CoreAlgorithm::~CoreAlgorithm()
{
}


std::unique_ptr<CorrectionAlgorithm> CoreAlgorithm::Clone()
{
    return std::unique_ptr<CorrectionAlgorithm>(new CoreAlgorithm(*this));
}

FloatM CoreAlgorithm::CorrectWaveform(RfSubsystem &hardware, FloatM1D &iArray, FloatM1D &qArray, SignalInfo &WaveformInfo, int debug)
{ 

     UnsignedS originalNumSamples = iArray.GetSize();
     
     FloatM1D refAry;
     VSA.Math.NormalizeToRss ( iArray , qArray );
     VSA.Math.InterleaveComplex( iArray , qArray , refAry);
     
     CAL_ALGORITHM::WaveCompressor compressor;
     refAry = compressor.CompressWaveform(refAry, WaveformInfo.SampleRate());
     
     VSA.Math.DeInterleaveComplex(refAry, iArray, qArray);
     
     UnsignedS modulo = hardware.GetSourceModuloRestriction();
     UnsignedS fftSize = CAL_ALGORITHM::FindGoodFftSize(refAry.GetSize()/2, modulo);


     iArray.Resize(fftSize);
     qArray.Resize(fftSize);
     refAry.Resize(fftSize*2);
     

    std::cout << "Calibrating using Generic Cal V1.1:" << std::endl;
    std::cout << "         |------------------------| 100%" << std::endl;
    std::cout << "Progress: " ;

    UnsignedS srcSz = refAry.GetSize();
    FloatM1D inErrAry  ( srcSz );
    FloatM1D inErrAcc  ( srcSz );
    FloatM1D inAryCplxCorr ( srcSz );

    IntS errCount = 0;
    CalLogger logger(IsActive(debug, debugType::collectLogs));
    UnsignedS maxIteration(12);
    
    if(IsActive(debug, debugType::disableIteration) )
        maxIteration = 1;
    
    FloatM1D errorValues(maxIteration);
    FloatM1D errorSlopes(maxIteration - 1);
    FloatM errorval;
    FloatM errorSlope;

    for ( UnsignedS k = 0 ; k < maxIteration ; ++k )
    {
        logger.LogMessage("--------------> Entering Correction Iteration = " +CONV.UnsignedToString(k), 1);
        std::cout << "**";
        
        FloatS captureSampleRate;
        if(!SYS.TesterSimulated()){
            captureSampleRate= hardware.SetupLoopback(iArray, qArray, WaveformInfo, debug);
        }

        FloatM1D capAry;
        if(SYS.TesterSimulated() && IsActive(debug, debugType::simImpairments)){
            capAry = AddChannelImpairments(iArray, qArray, WaveformInfo.SampleRate());
        }
        else {
            hardware.MeasureLoopback(capAry); 
        }
        logger.LogData("MeasureTimeDomain_" +CONV.UnsignedToString(k), "tag", capAry, 2); 
#ifdef TD_CORRECT_DEBUG
        PinM myPin="RF32_1";//("RF32_1");  
        AnalyzerLink::SendTimeDomain(("CapAry"+k)+WaveformInfo.WaveName(), myPin, capAry, captureSampleRate);
#endif
        FloatM1D outAry = CAL_ALGORITHM::IncreaseBandwidthCplx(capAry, srcSz);
#ifdef TD_CORRECT_DEBUG        
        AnalyzerLink::SendTimeDomain(("CapAryIncreaseBw"+k)+WaveformInfo.WaveName(), myPin, outAry, WaveformInfo.SampleRate());
        StringS pathSave = "/u/cionita/projectsUnison/SPR191951_IqCal/NW_ENG_PAX11/";
        VSA.Math.WriteFloatArray( (pathSave+("CapAryIncreaseBw"+ k)+WaveformInfo.WaveName()+".txt"), outAry, Ascii );
#endif        
        FloatM previousErrVal = errorval;
        errorval = CAL_ALGORITHM::CalcTimeDomainErrorGeneric(outAry, refAry, inErrAry, WaveformInfo);
        
#ifdef TD_CORRECT_DEBUG
        // StringS pathSave = "/u/cionita/projectsUnison/SPR191951_IqCal/NW_ENG_PAX11/";
        VSA.Math.WriteFloatArray( (pathSave+("ErrorWave"+k)+WaveformInfo.WaveName()+".txt"), inErrAry, Ascii );
        AnalyzerLink::SendTimeDomain(("ErrorWave"+k)+WaveformInfo.WaveName(), myPin, inErrAry, WaveformInfo.SampleRate());
        AnalyzerLink::SendTimeDomain(("OutAry"+k)+WaveformInfo.WaveName(), myPin, outAry, WaveformInfo.SampleRate());
        AnalyzerLink::SendTimeDomain(("RefAry")+WaveformInfo.WaveName(), myPin, refAry, WaveformInfo.SampleRate());
#endif        
        errorValues.SetValue(k, errorval);
        errorSlope = errorval - previousErrVal;
        if(k > 0) { errorSlopes.SetValue(k - 1, errorSlope); }

        logger.LogData("CorrectedTimeDomain_" +CONV.UnsignedToString(k), "tag", outAry);
        logger.LogMessage("Error value after correction = " + CONV.FloatToString(errorval));
#ifdef TD_CORRECT_DEBUG
        std::cout<< " k = "<< k<<"Error value after correction = " << CONV.FloatToString(errorval)  <<std::endl;
#endif


        BoolS saveResults = true;
        for ( SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
            if ( isnan ( float ( errorval [ *si ] ) ) )
                saveResults =false;
          
        if ( saveResults )
        {
            inErrAcc  += inErrAry;// * ( 0.20 + 0.8 / ( k + 1 ) );
            inAryCplxCorr = refAry + inErrAcc;
            
            VSA.Math.NormalizeToRss ( inAryCplxCorr );
            VSA.Math.DeInterleaveComplex(inAryCplxCorr, iArray, qArray);
        }
        else
        {
            ++errCount;
            k -= 1;
        }
        
        if ( errCount > 10 ) {
            break;
        }
        
        if( (k > 0) && (errorSlope > -0.001)) {
            break;
        }

    } // end of for ( k = 0 ; k < kmax ; ++k )
    
    inAryCplxCorr = compressor.DecompressWaveform(inAryCplxCorr, WaveformInfo.SampleRate());
    VSA.Math.DeInterleaveComplex(inAryCplxCorr, iArray, qArray);
    iArray.Resize(originalNumSamples);
    qArray.Resize(originalNumSamples);
    
    logger.WriteLogFiles();
    if(IsActive(debug, debugType::enablePrintouts)) {
        VSAPlotter::PLOT.BasicLine("Error val", "Error", "tag", errorValues);
        VSAPlotter::PLOT.BasicLine("Error slope", "Error", "tag", errorSlopes);
    }    

    //leave no trace of rf setups, waveforms in memory, etc when cal is done
    if(!SYS.TesterSimulated()){
        hardware.Cleanup();
    }

    std::cout << " DONE!\n";
    
    return errorval;
}

    };
};
