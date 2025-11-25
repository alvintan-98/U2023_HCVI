///////////////////////////////////////////////////////////////////
//Name:          ModDemodPowerSpectrum.h
//Purpose:       RF Power Spectrum
//Author:        James Kondel
//Copyright:     (c) LTXC 2013
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0           Mar 14, 2013   Created
///////////////////////////////////////////////////////////////////

#pragma once  

#ifndef _MOD_POWER_SPECTRUM_H_
#define _MOD_POWER_SPECTRUM_H_
      
#include "ModDemodSpectrum.h"

typedef struct
{
    FloatM FundamentalToneSpacing;
    FloatM FundamentalTone1PowerdBm;
    FloatM FundamentalTone2PowerdBm;
    FloatM FundamentalTone1Frequency;
    FloatM FundamentalTone2Frequency;
    FloatM Imd3Tone1PowerdBm;
    FloatM Imd3Tone2PowerdBm;
    FloatM Imd3Tone1Frequency;
    FloatM Imd3Tone2Frequency;
    FloatM Ip3Tone1;
    FloatM Ip3Tone2;


}ImdResults;


class RfPowerSpectrum  
{
    public:
        RfPowerSpectrum();
        ~RfPowerSpectrum();
        
        ///\brief Provides the complex time domain information from which the spectrum will be created
		    ///
		    ///The RfPowerSpectrum class will take the time domain information provided to this api and compute the spectrum directly
		    ///
		    ///@param [in] complexTimeDomain Complex time domain array
		    ///@param [in] sampleRate	Sample rate in Hz of the complex time domain array
        ///@param [in] rbw  Desired resolution bandwidth
        ///@param [in] centerFreq Center frequency of the spectrum, in Hz. 
        ///@param [in] percentOverlap Percentage of consecutive time slices to overlap. Default is 50% overlap (0.5)
        void CreateFromCplxTime(FloatM1D &complexTimeDomain, const FloatS &sampleRate, const FloatS &rbw, const FloatS &centerFreq, const FloatS &percentOverlap = 0.5);
        
        ///\brief Provides the real time domain information from which the spectrum will be created
        ///
        ///The RfPowerSpectrum class will take the time domain information provided to this api and compute the spectrum directly
        ///
        ///@param [in] realTimeDomain Real time domain array
        ///@param [in] sampleRate Sample rate in Hz of the input time domain array
        ///@param [in] rbw  Desired resolution bandwidth
        ///@param [in] startFreq Starting frequency of the spectrum, in Hz. For RF measurements this would be the absolute value of the RF LO offset frequency.
        ///@param [in] percentOverlap Percentage of consecutive time slices to overlap. Default is 50% overlap (0.5)
        void CreateFromRealTime(FloatM1D &realTimeDomain, const FloatS &sampleRate, const FloatS &rbw, const FloatS &startFreq, const FloatS &percentOverlap = 0.5);
        
        ///\brief Plot the spectrum object to the data analysis tool. 
        ///
        ///Plot the spectrum to the data analysis tool. This api will plot both the spectrum and any markers that have been set. 
        ///
        ///@param [in] plotTag Optional string to name the plot workspace in the data analysis tool
        ///
        void Plot(const StringS &plotTag= "");
        
        
        ///\brief Returns the effective resolution bandwidth utilized in the spectral analysis
        FloatS GetRbw(){return(m_rbw);};
        
        
        ///\brief Returns the total power of the spectrum integrated over the specified bandwidth and centered at the specified centerFreq
        FloatM GetBandPower(const FloatM &centerFreq, const FloatS &bandwidth);
        
        ///\brief Returns the maximum power value found in the spectrum
        FloatM GetPeakPower();
        
        ///\brief Returns the maximum power value found within the specified bandwidth cantered at the specified centerFreq
        FloatM GetPeakPower(const FloatM &centerFreq, const FloatS &bandwidth);
        
        ///\brief Locates a single tone in the spectrum and returns the total power of this tone. 
        FloatM GetTonePower();
        
        ///\brief Returns the total power of a single tone located at the specified frequency
        FloatM GetTonePower(const FloatM &frequency);
        
        ///\brief Calculates the intermodulation distortion of a two tone signal
        ImdResults GetIMD();
        
        ///\brief Returns the starting frequency of the spectrum
        FloatS GetStartFrequency(){return(m_fStart);};
        
        ///\brief Returns the spectrum aray 
        FloatM1D GetPowerSpectrumArray();
        
        ///\brief Sets a band marker centered at the specified centerFreq, spanning the specified bandwidth and set to a value of valuedBm. 
        void SetBandMarker(const FloatM &centerFreq, const FloatS &bandwidth, const FloatM &valuedBm);
        
        ///\brief Draws a linear marker starting at startFreq and startValuedBm and stopping at stopFreq and stopValuedBm
        void SetLinearMarker(const FloatM &startFreq, const FloatM &startValuedBm, const FloatM &stopFreq, const FloatM &stopValuedBm);
    
		///\brief Compares the spectrum array to the marker array. The returned Bool is set TRUE if any portion of the spectrum within the specified bandwidth/centerFreq is greater than the marker array.
        BoolM MarkerMask(const FloatM &centerFreq, const FloatS &bandwidth);
        
        ///\brief Sets the signal bandwidth used when plotting the spectrum and marker arrays. 
        void SetPlotBandwidth(const FloatS &bandwidth, const FloatS &centerFreq = UTL_VOID);
        
        
    private:
        
        
        FloatM1D m_PowerSpectrum;
        FloatS m_rbw;   //bin resolution of spectrum
        FloatS m_fStart;    //start frequency of spectrum
        
        FloatS m_PlotBandwidth;
        FloatS m_PlotCenterFreq;
        
        BoolS m_complex;
        
        FloatM1D m_MarkerSpectrum;


};




#endif
