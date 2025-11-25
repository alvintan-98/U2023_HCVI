#include "Routines.h"
#include "DlogMod.h"
#include <iostream>
#include <ctime>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//#include <chrono>
//#include <random>

//unsigned valueSeed;

TestParameters EVMPARAMS;

TMResultM ExampleFunction()
{
    TMResultM results(TM_PASS); //TM_PASS, TM_FAIL, TM_NOTEST

    return results;
}

TMResultM onLoad()
{
    //valueSeed = std::chrono::system_clock::now().time_since_epoch().count();
    //std::cout << "********** Noise Generator Seed Initialized *************" << std::endl;
    
    return TM_PASS;
}


TMResultM onStart()
{   
    UnsignedS timingMode = 3;
    StringS titleStr     = "ModDemodTest";
ProfileTT::OnStartProfileTTime( timingMode, titleStr);
ProfileTT::SnapProfileTTimeDetail("BeginTesting");

    UnsignedS   useMyDlist  ("DlogModMode");
    DLOGMOD.DlogOnStart(useMyDlist);
    DLOGMOD.Text("");
    //std::cout << "********** DLOGMOD Opened *************" << std::endl;
    
    return TM_PASS;
    
}


void onStop()
{
    TMResultM localResult(TM_NOTEST);
    double      totalTT         		= ProfileTT::OnStopProfileTTime 	()/1000; // in seconds
    FloatM      measuredTT      	= totalTT;

    double      indexT          		= ProfileTT::GetIndexTime      		()/1000; // in seconds
    FloatM      indexTT         		= indexT;
    
    DLOGMOD.Text("");
    //DLOGMOD.ValueLS 		( indexTT        		, 9998  , localResult );
    DLOGMOD.ValueLS 		( measuredTT   	, 9999  , localResult );
    DLOGMOD.DlogOnStop();
    std::cout << "********** DLOGMOD Closed *************" << std::endl;
    
    EVMPARAMS.TestData.clear();
    EVMPARAMS.limitTest.clear();
    
}


bool IsEnvSet(const char* env)
{
    const char* value = getenv(env);
    return (value && (strlen(value) > 0));
}

bool IsLongRunEnvBuild()
{
    return ( IsEnvSet("DO_VALGRIND") ||
            IsEnvSet("DO_HELGRIND") ||
            IsEnvSet("DO_CALLGRIND") ||
            IsEnvSet("DO_GCOV") ||
            IsEnvSet("PRE_UT"));
}


void DemodTest::addCarrierRotation(FloatS degRot)
{
    FloatM1D ITimeDomain;
    FloatM1D QTimeDomain;
    
    VSA.Math.DeInterleaveComplex             (MeasuredTimeDomainWaveform, ITimeDomain, QTimeDomain);
    VSA.Math.CarrierRotation                 (ITimeDomain, QTimeDomain, degRot);
    VSA.Math.InterleaveComplex               (ITimeDomain, QTimeDomain, MeasuredTimeDomainWaveform);
}




void DemodTest::addNoise(FloatS sigma)
{
    FloatS1D whiteNoise                (BBTimeDomainWaveform.GetSize());
    //VSA.Math.GaussianNoise             (0.0, sigma, whiteNoise);
    unsigned index;
    UnsignedS noiseSize= whiteNoise.GetSize();
    double uniform1, uniform2, gauss, powr;
    srand((unsigned)clock());
    double *start, *end;

    whiteNoise.GetPointers(start,end);
    for(index=0; index< noiseSize; index++)
   {
       do {
		uniform1 =2.0 * ((double)rand()/(double)RAND_MAX);
		uniform2 =2.0 * ((double)rand()/(double)RAND_MAX);

		uniform1 -= 1.0;
		uniform2 -= 1.0;
		powr = uniform1*uniform1 + uniform2*uniform2;
       } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
   }
    VSA.Math.NormalizeToPeak           (MeasuredTimeDomainWaveform);
    MeasuredTimeDomainWaveform       = MeasuredTimeDomainWaveform + whiteNoise;
VSAPlotter::PLOT.BasicLine("check", "noisecheck", "noise", MeasuredTimeDomainWaveform);
}


 void DemodTest::addNoise(FloatS sigma, unsigned Seed)
{
FloatS1D whiteNoise                (BBTimeDomainWaveform.GetSize());
    //VSA.Math.GaussianNoise             (0.0, sigma, whiteNoise);
    UnsignedS noiseSize= whiteNoise.GetSize(); 
    int index;
    double uniform1, uniform2, gauss, powr;
    srand((unsigned)Seed);
    double *start, *end;

    whiteNoise.GetPointers(start,end);
    for(index=0; index< noiseSize; index++)
   {
       do {
		uniform1 =2.0 * ((double)rand()/(double)RAND_MAX);
		uniform2 =2.0 * ((double)rand()/(double)RAND_MAX);

		uniform1 -= 1.0;
		uniform2 -= 1.0;
		powr = uniform1*uniform1 + uniform2*uniform2;
       } while (powr>=1.0);
       powr = MATH.Sqrt((-2.0*MATH.Ln(FloatS(powr)))/FloatS(powr));
       gauss = uniform1*powr;
       start[index] = gauss*sigma;
   }
    VSA.Math.NormalizeToPeak           (MeasuredTimeDomainWaveform);
    MeasuredTimeDomainWaveform       = MeasuredTimeDomainWaveform + whiteNoise;
    
}




    



void DemodTest::addQuadErr(FloatS phaseShift)
{
    MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
    FloatM1D ITimeDomain;
    FloatM1D QTimeDomain;
    
    VSA.Math.DeInterleaveComplex(MeasuredTimeDomainWaveform, ITimeDomain, QTimeDomain);
    VSA.Math.QuadraturePhaseCorrection(ITimeDomain, QTimeDomain, phaseShift);
    VSA.Math.InterleaveComplex(ITimeDomain, QTimeDomain, MeasuredTimeDomainWaveform);
    
    
}


void DemodTest::addMagnitudeErr()
{
    FloatS rampFactor;
    FloatS1D tempMag = MeasuredTimeDomainWaveform[SITE_1];
    for (int i=0; i < BBTimeDomainWaveform.GetSize(); ++i)
    {   
        rampFactor = i;
        tempMag[i] = (1.0 + i/(12.0*BBTimeDomainWaveform.GetSize()))*BBTimeDomainWaveform[SITE_1][i];
    }
    MeasuredTimeDomainWaveform = tempMag;
    
}

void DemodTest::resetToIdeal()
{
    MeasuredTimeDomainWaveform = BBTimeDomainWaveform;
}
