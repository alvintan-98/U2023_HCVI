///////////////////////////////////////////////////////////////////
//Name:          ModDemodIQCal.h
//Purpose:       I/Q Modulator Calibration Wrapper
//Author:        James Kondel
//Copyright:     (c) LTXC 2014
///////////////////////////////////////////////////////////////////
//Rev           Date           Comment
//1.0          Nov 11, 2014    Created
//
///////////////////////////////////////////////////////////////////


#ifndef _MD_MODULATOR_CAL_H_
#define _MD_MODULATOR_CAL_H_

#include "Unison.h"
#include "ModDemod.h"
 

#include "ModDemodIQCorrection.h"
#include "IQModulatorCal.h"
#include "ModDemodRecorder.h"  
 
enum IQCalibrationRunMode{IQ_CAL_RUN_IMMEDIATE_AS_REQUIRED, IQ_CAL_RUN_DEFERRED}; 

class IqCalibration:public IqCorrector
{

    public:
        IqCalibration();
        IqCalibration(const IqCalibration& that);
        ~IqCalibration();
        
        ///\brief Set the IQ Calibration mode. Either run immediate or run later
        ///
        ///Sets the IQ calibration mode. The default mode is IQ_CAL_RUN_IMMEDIATE_AS_REQUIRED which
        ///will initiate an IQ calibration whenver required during the execution of the test program. 
        ///Please note that this calibration will present a 0dBm signal at the pins being calibrated. 
        ///If the device is unable to handle this 0dBm signal the run mode can be set to IQ_CAL_RUN_DEFERRED
        ///which will require running the calibration at a later time
        ///
        ///@param [in] mode IQCalibrationRunMode  Sets the run mode
        void SetIqCalibrationRunMode(const IQCalibrationRunMode &mode);
        
      
        
        void AddCalPoint(const FloatS &frequency, const PinM &rfPin);
        void ClearCalPoints();
        void RunCalibration();
        
        
        ///\brief Applies IQ calibration to a waveform
        ///
        ///This API will apply calibration to a baseband waveform. 
        virtual void ApplyCorrection(FloatM1D &iArray, FloatM1D &qArray, FloatS &sampleRate, const FloatS &awgFilter, const FloatM &RfFrequency, const PinM &RfSourcePin );
        
        ///\brief Does this calibration require a unique waveform per center frequency? Yes!
        virtual BoolS RequiresWaveformPerCenterFreq(){return(true);};
        
        ///\brief Required clone method. 
        virtual IqCorrector * Clone();
        
        
        
    private://JPK: Need namespace to avoid clashing when cal lib is being developed standalone
#ifdef NOTSTANDALONEIQCAL
        MDIQCALIBRATION::
#endif
    IQModulatorCal m_CorrectionAlgo;
       
        CalFreqRecorder m_FreqRecorder;
        
        std::string m_recorderPath;


};

class IqCalibrationRegistrar:public IqCorrectorRegistrar
{
public:
    IqCalibrationRegistrar():IqCorrectorRegistrar("IqCalibration"){};


};

extern IqCalibrationRegistrar IQCALREG;









#endif
