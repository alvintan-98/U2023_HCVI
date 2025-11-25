///////////////////////////////////////////////////////////////////
//Name:          ModDemodIQCorrection.h
//Purpose:       IQ Correction Interface
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Sep 26, 2014   Created
///////////////////////////////////////////////////////////////////
#ifndef _MD_IQ_CORR_H_
#define _MD_IQ_CORR_H_

#include "Unison.h"
#include <stdio.h>




class IqCorrector
{
	public:
		IqCorrector(std::string implementationName);
        
     IqCorrector& operator=(const IqCorrector& that);
     IqCorrector(const IqCorrector& that);
     
		~IqCorrector();
		
     virtual void LoadCorrectionFactors(){};
		 virtual void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin  );
		 virtual BoolS RequiresWaveformPerCenterFreq(); //Return true if the calibration technique requires loading a waveform per frequency
	
	  virtual IqCorrector * Clone() {return(new IqCorrector(*this));};
      
      std::string  GetName();
	
	    
     private:
        std::string m_implName;
	
	
	
	
};


class IqCorrectorRegistrar
{
    public:
        IqCorrectorRegistrar(std::string implementationName);
        ~IqCorrectorRegistrar();
        
    private:
         
        std::string m_implName;
};

 

class SimpleCorrector:public IqCorrector
{

    public:
        SimpleCorrector():IqCorrector("SimpleCorrector"){};
        SimpleCorrector(const SimpleCorrector& that);
        ~SimpleCorrector(){};
        
 virtual void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin ){printf("YAY\n");};

  virtual IqCorrector * Clone() {printf("derived clone\n");return(static_cast<IqCorrector*> (new SimpleCorrector(*this)));};


};


#endif
