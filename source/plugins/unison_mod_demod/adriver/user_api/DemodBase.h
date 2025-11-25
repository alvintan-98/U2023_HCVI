///////////////////////////////////////////////////////////////////
//Name:          LteDemodDsp.h
//Purpose:       Demodulator Calculaton Base class
//Author:        James Kondel
//Copyright:     (c) LTXC 2015
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           April 2, 2015   Created		 
///////////////////////////////////////////////////////////////////
#pragma once

  
namespace UTL {
    namespace APPS { 

        class FftInterface;

        enum DemodulatorErrorCodes{DEMOD_OK, DEMOD_ERROR_BAD_ALLOC, DEMOD_BAD_PARAMETER, DEMOD_BAD_ARRAY_SIZE, DEMOD_GENERIC_PROBLEM};
        class DemodulatorBase
        {
	public:
		DemodulatorBase(FftInterface *fftAlgo){m_Fft = fftAlgo;};
		virtual ~DemodulatorBase(){};
		
		
		virtual int RunCalc() = 0;
		virtual bool CheckParams() = 0;
		
		
	protected:
		FftInterface *m_Fft;
	
        };

    }; // namespace APPS
};     // namespace UTL
