#ifndef _DIG_SIMPLE_H_
#define _DIG_SIMPLE_H_

#include "UnisonDiag.h"
#include <map>

#define DIG_CLK_WAIT_VAL_ADDR   0xC00
#define DIG_DIN_ADDR            0xC04
#define DIG_DOUT_ADDR           0xC08

#define ENABLE_DISABLE_ADC false
  
enum DigChannel {DIG_CHAN_1=1, DIG_CHAN_2=2, DIG_CHAN_3=3, DIG_CHAN_4=4, DIG_CHAN_ALL=5}; 
enum DigPattern {DIG_NORMAL = 0, DIG_MIDSCALE_SHORT, DIG_POSITIVE_FS, DIG_NEGATIVE_FS, DIG_CHECKERBOARD, DIG_PN23, DIG_PN9, DIG_TOGGLE};
enum DigFreqType {DIG_FREQ_IF = 0, DIG_FREQ_LO };
class NhDig   
{
    public:
        NhDig();
       ~NhDig();
       
       
       void Initialize();
       void ConnectToIf();
       
       void Calibrate();
       void SetIFDcNull();
       double GetDcNullVoltage(DigChannel chan);
       void DumpRelays();
       
       void EnableAdcOutputs();
       void DisableAdcOutputs();
       
       
       void SetCalDac(DigChannel chan, double voltage);
       
       void SetSampleRate(double fs);
       bool StartCapture(unsigned Npoints, unsigned Naverages, double timeout);   
       void ReadWaveform(DigChannel chan, unsigned Nsamples, FloatS1D &waveform);
       void ReadWaveformRaw(DigChannel chan, unsigned Nsamples, UnsignedS1D &waveform);
       void SetDecimation(double ncoFreq, unsigned decimationRatio);
       
       //new Function. Low level digitizer setup and start of capture
       void StartDigitizer(double clockFreq, unsigned deciRatio, double NCOFreq, unsigned Npts, unsigned Naverages);
       void StartDigitizer(double FS, unsigned Npts, unsigned Naverages);
       void StartDigitizer(double FS, unsigned Npts, unsigned Naverages, double Carrier, DigFreqType type, double LoOrIfFreq);
       void StartDigitizer(double clockFreq, unsigned deciRatio, unsigned Npts, unsigned Naverages, double Carrier, DigFreqType type, double LoOrIfFreq);
       
       //This function will attempt to make a glitch free capture of a cw tone. 
       void CaptureCW(const DigChannel &chan, const double &fs, const unsigned &Nsamples, const unsigned &Naverages, FloatS1D &waveform);
       
       void SetDCODelay(const DigChannel &chan, const unsigned &delay);
       private:
            unsigned long fw_ver;
            double fs_cache;
            unsigned Npoints_cache;
            unsigned Naverages_cache;
            bool raw_waveform_exists;
            UnsignedS1D raw_waveform;
            FloatS1D float_waveform;
            
            std::map<DigChannel, UnsignedS> digchan_to_index_map;
            std::map<DigChannel, unsigned> chantoadd;
            
            void ReadMemory(unsigned saddr,  unsigned *data, unsigned nelm);
            
            //From Rich
            void ADC_Write_DigReg(unsigned ADC_CHAN, unsigned reg, unsigned value);
            
            void LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept );


            //Calibration Stuff
            double calDcNullIntercept[4];
            double calDcNullSlope[4];
            
            bool calibrationRan;

            bool AdcOutputsAreEnabled;
 
};
 


#endif
