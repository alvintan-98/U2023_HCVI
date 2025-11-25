#include <Demod_Test_Math.h>

#include "support_lib/rf/rfUnitTestDebug.h"
#include "Routines.h"


TMResultM testPolyFit()
{
    TMResultM  localTMResult(TM_PASS);

    StringS fileName = "../datasets/amtoam_linear.txt";

    FloatS1D datasetInterleaved;
    FloatS1D xDeinterleavedS1D, yDeinterleavedS1D;
    FloatS1D yFitted;
    FloatS1D fittedInterleavedS1D;

    datasetInterleaved.Resize(1,0);
    VSA.Math.GetFloatArray(fileName, datasetInterleaved, AsciiCsv);
    if(datasetInterleaved.GetSize() != 38556)
    {
        std::cout << "Dataset file has been modified! Expected number of lines is 38556, found "<< datasetInterleaved.GetSize()<<"."<<std::endl;
        return(TM_FAIL);
    }

    xDeinterleavedS1D.Resize(1,0);
    yDeinterleavedS1D.Resize(1,0);
    VSA.Math.DeInterleaveComplex(datasetInterleaved, xDeinterleavedS1D, yDeinterleavedS1D);
    
    Sites mySites = ActiveSites;
    FloatM1D xDeinterleavedM1D, yDeinterleavedM1D;
    xDeinterleavedM1D.Resize(xDeinterleavedS1D.GetSize());
    yDeinterleavedM1D.Resize(yDeinterleavedS1D.GetSize());

    for (SiteIter site = mySites.Begin(); !site.End(); ++site ) 
	{
	    xDeinterleavedM1D[*site] = xDeinterleavedS1D;   
	    yDeinterleavedM1D[*site] = yDeinterleavedS1D;
	}

    FloatM1D polyCoeffVectorM1D;
    UnsignedS numPolyCoeffS = 4;
    VSA.Math.PolyFit(yDeinterleavedM1D, xDeinterleavedM1D, numPolyCoeffS, polyCoeffVectorM1D); //This call tests both FloatS1D and FloatM1D

    const FloatS coefficientDelta = 0.0001;
    const FloatS expectedC0 =  0.998944; 
    const FloatS expectedC1 = -0.0219924; 
    const FloatS expectedC2 =  0.0347958; 
    const FloatS expectedC3 = -0.0399677;

    FloatM resultC0 = polyCoeffVectorM1D[0];
    FloatM resultC1 = polyCoeffVectorM1D[1];
    FloatM resultC2 = polyCoeffVectorM1D[2];
    FloatM resultC3 = polyCoeffVectorM1D[3];
    
	localTMResult |= DLOG.Value(UTL_VOID, resultC0, expectedC0 - coefficientDelta, expectedC0 + coefficientDelta);
    if (localTMResult == TM_FAIL)
        std::cout << "Expected c0: " << expectedC0   << " Result " << resultC0  << std::endl;

    localTMResult |= DLOG.Value(UTL_VOID, resultC1, expectedC1 - coefficientDelta, expectedC1 + coefficientDelta);
    if (localTMResult == TM_FAIL)
        std::cout << "Expected c1: " << expectedC1   << " Result " << resultC1  << std::endl;

    localTMResult |= DLOG.Value(UTL_VOID, resultC2, expectedC2 - coefficientDelta, expectedC2 + coefficientDelta);
    if (localTMResult == TM_FAIL)
        std::cout << "Expected c2: " << expectedC2   << " Result " << resultC2  << std::endl;

    localTMResult |= DLOG.Value(UTL_VOID, resultC3, expectedC3  - coefficientDelta, expectedC3 + coefficientDelta);
    if (localTMResult == TM_FAIL)
    {
        std::cout << "Expected c3: " << expectedC3   << " Result " << resultC3  << std::endl;
        std::cout<<"mathPolyFit Result " << localTMResult << std::endl;
    }

    return(localTMResult);
}

FloatM computeTimeAlignmentErrorRmsAvg(const FloatM1D &reference, const FloatM1D &outputAligned){
    FloatM1D outputCaptureNormalized = outputAligned;
    FloatM1D inputCapture = reference;
    int errorArrayLength = reference.GetSize();
    outputCaptureNormalized.Resize(errorArrayLength);
    inputCapture.Resize(errorArrayLength);
    FloatM1D outputEnvelopeTemp;
    VSA.Math.Envelope(outputAligned, outputEnvelopeTemp);
    FloatM averageOutputTemp = MATH.Average(outputEnvelopeTemp);
    VSA.Math.NormalizeToRss(inputCapture);
    FloatM1D inputCaptureEnvelopeTemp;
    VSA.Math.Envelope(inputCapture, inputCaptureEnvelopeTemp);
    FloatM averageInputCaptureTemp = MATH.Average(inputCaptureEnvelopeTemp);
    FloatM outputGainTemp    = averageOutputTemp/averageInputCaptureTemp;
    outputCaptureNormalized /= outputGainTemp;
    FloatM1D errorAlignmentRaw(errorArrayLength);
    errorAlignmentRaw = outputCaptureNormalized - inputCapture; 
    FloatM1D errorAlignmentRMS(errorArrayLength/2);
    FloatM1D errorAlignmentI(errorArrayLength/2);
    FloatM1D errorAlignmentQ(errorArrayLength/2);
    FloatM errorAlignmentRMSSum = 0;
    for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator){
        errorAlignmentRMSSum[*siterator] = 0;
        for(size_t i=0; i<errorAlignmentRMS.GetSize(); i++){
            errorAlignmentRMS[*siterator][i] = std::sqrt((errorAlignmentRaw[*siterator][i+i]*errorAlignmentRaw[*siterator][i+i]) + (errorAlignmentRaw[*siterator][i+i+1]*errorAlignmentRaw[*siterator][i+i+1]));
            errorAlignmentRMSSum[*siterator] += errorAlignmentRMS[*siterator][i];

            errorAlignmentI[*siterator][i] = errorAlignmentRaw[*siterator][i+i];
            errorAlignmentQ[*siterator][i] = errorAlignmentRaw[*siterator][i+i+1];
        }
    }
    // std::cout<<" errorAlignmentRMSSum[*ActiveSites.Begin()]--SLICED "<<errorAlignmentRMSSum[*ActiveSites.Begin()]<<" RMSaverage--SLICED "<<errorAlignmentRMSSum[*ActiveSites.Begin()]/errorAlignmentRMS.GetSize()<<std::endl;
    return(errorAlignmentRMSSum/errorAlignmentRMS.GetSize());
}

TMResultM timeAlignmentTest()
{
    TMResultM  localTMResult(TM_PASS);
    TMResultM  tmpTMResult(TM_PASS);

    //This test verifies the time alignment from two captures (incident and DUT output) taken from a Mini-Circuits LNA device from a tester
    //It compares the RMSE between a time domain (before and after alignment) and the reference waveform. It is expected that the time aligned 
    //waveform returns the smallest RMSE compared to the non-time aligned waveform.

    FloatS sampleRate = 85e6;
    FloatS alignmentBandwidth = 0; //computed internally
    FloatM1D outputAligned;
    FloatM errorRmsAverage = 0;

    //DUT Incident
    StringS waveFileIncident = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/rawLnaDutMeasurementIncidentFs85M.bin";
    FloatS1D measIncidentS1D;
    VSA.Math.GetFloatArray(waveFileIncident, measIncidentS1D);
    FloatM1D measIncident = measIncidentS1D;

    //DUT Output
    StringS waveFileMeasOutput = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/rawLnaDutMeasurementOutputFs85M.bin";
    FloatS1D waveFileMeasOutS1D;
    VSA.Math.GetFloatArray(waveFileMeasOutput, waveFileMeasOutS1D);
    FloatM1D measOutput = waveFileMeasOutS1D;

    //Reference
    StringS waveFileRef = "/vobs/source/plugins/unison_mod_demod/adriver/unit_test/SUT/waveforms/rawWlan40MEhtReferenceFs85M.bin";
    FloatS1D waveFileRefS1D;
    VSA.Math.GetFloatArray(waveFileRef, waveFileRefS1D);
    FloatM1D reference = waveFileRefS1D;
    FloatM expectedErrorRmsAvg = 999; const FloatS expectedErrorRmsAvgDelta = 0.00001;

    //Slice parameters [slicing time domain from 30usec to 100usec and apply alignment to entire time domain]
    FloatS startArrayTimeSliced = 30e-6;
    IntS startSampleSliced = (sampleRate * startArrayTimeSliced) *2;
    FloatS stopArrayTimeSliced = startArrayTimeSliced + 100.0e-6;
    IntS stopSampleSliced = (sampleRate * stopArrayTimeSliced) *2;


    //Full waveform incident
    VSA.Math.signalAlignment(reference, measIncident, sampleRate, alignmentBandwidth, outputAligned, false);
    errorRmsAverage = computeTimeAlignmentErrorRmsAvg(reference, outputAligned);
    expectedErrorRmsAvg = 0.00627729;
    tmpTMResult |= DLOG.Value(UTL_VOID, errorRmsAverage, expectedErrorRmsAvg - expectedErrorRmsAvgDelta, expectedErrorRmsAvg + expectedErrorRmsAvgDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected timeAlignment average RMS error [full wave incident]: "     << expectedErrorRmsAvg    << " Result "<<  errorRmsAverage       << std::endl; tmpTMResult = TM_PASS;

    //sliced incident
    VSA.Math.signalAlignmentSliced(reference, measIncident, startSampleSliced, stopSampleSliced, sampleRate, alignmentBandwidth, outputAligned, false);
    errorRmsAverage = computeTimeAlignmentErrorRmsAvg(reference, outputAligned);
    expectedErrorRmsAvg = 0.00628246; // this shows that either full waveform OR sliced result in good time alignment performance!
    tmpTMResult |= DLOG.Value(UTL_VOID, errorRmsAverage, expectedErrorRmsAvg - expectedErrorRmsAvgDelta, expectedErrorRmsAvg + expectedErrorRmsAvgDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected timeAlignment average RMS error [sliced wave incident]: "     << expectedErrorRmsAvg    << " Result "<<  errorRmsAverage       << std::endl; tmpTMResult = TM_PASS;
    
    
    //Full waveform measurement DUT output
    VSA.Math.signalAlignment(reference, measOutput, sampleRate, alignmentBandwidth, outputAligned, false);
    errorRmsAverage = computeTimeAlignmentErrorRmsAvg(reference, outputAligned);
    expectedErrorRmsAvg = 0.00783258;
    tmpTMResult |= DLOG.Value(UTL_VOID, errorRmsAverage, expectedErrorRmsAvg - expectedErrorRmsAvgDelta, expectedErrorRmsAvg + expectedErrorRmsAvgDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected timeAlignment average RMS error [full wave output]: "     << expectedErrorRmsAvg    << " Result "<<  errorRmsAverage       << std::endl; tmpTMResult = TM_PASS;

    //sliced measurement DUT output
    VSA.Math.signalAlignmentSliced(reference, measOutput, startSampleSliced, stopSampleSliced, sampleRate, alignmentBandwidth, outputAligned, false);
    errorRmsAverage = computeTimeAlignmentErrorRmsAvg(reference, outputAligned);
    expectedErrorRmsAvg = 0.00783313; // this shows that either full waveform OR sliced result in good time alignment performance!
    tmpTMResult |= DLOG.Value(UTL_VOID, errorRmsAverage, expectedErrorRmsAvg - expectedErrorRmsAvgDelta, expectedErrorRmsAvg + expectedErrorRmsAvgDelta);
    localTMResult |= tmpTMResult;
    if (tmpTMResult == TM_FAIL)
        std::cout << "Expected timeAlignment average RMS error [sliced wave output]: "     << expectedErrorRmsAvg    << " Result "<<  errorRmsAverage       << std::endl; tmpTMResult = TM_PASS;


    if (localTMResult == TM_FAIL)
        std::cout<<"timeAlignmentTest Result " << localTMResult << std::endl;

    return(localTMResult);
}