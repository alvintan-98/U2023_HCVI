#ifndef _FACTORY_CAL_H_
#define _FACTORY_CAL_H_

#define MIN_FM_IF_DSA 15.0
#define MIN_IF_DSA 0.0
#define NOM_LOOPBACK_LOSS  10.0

#include "DetectorCalfactor.h"
#include "NightHawkBox.h"
#include "PowerMeter.h"
#include <vector>


extern NightHawkCalTable newCaltable;      //Caltable for the Nighthawk Instrument

//Load an existing Caltable from file for a read/modify/write
TMResultM  LoadCaltable(BoolS loadIt);
TMResultM  WriteCalFile();
 
bool CheckForOverrange(DigChannel digChannel, double &maxv);
bool CheckForOverrange(DigChannel digChannel);
double MeasurePowerReal(DigChannel  digChannel,   unsigned UtpAverages, unsigned PowerAverages, double ifFreq);
double MeasureRxCalfactor(DigChannel  digChannel, double sig_power_in, unsigned UtpAverages, unsigned PowerAverages, double ifFreq);
double MeasurePower(DigChannel  digChannel, unsigned UtpAverages, unsigned PowerAverages, double ifFreq);

StringS SetupReceiverPath(unsigned thePort, double frequency, GainPath path, double rxdsa, double ifdsa);

 
void SetAwgCalfactors();

void PromptUserForOk(std::string message);


enum DIG_CAL_PATH{PATH_16 = 0, PATH_4, PATH_1P55, PATH_END};
enum DIG_TERM {TERM_50OHM = 0, TERM_HIZ, TERM_END};
typedef struct
{
    FloatS bbOffsetGainHlim;
    FloatS bbOffsetGainLlim;
    
    FloatS bbOffsetOffsetHlim;
    FloatS bbOffsetOffsetLlim;
    
    FloatS bbOffsetCheckHlim;
    FloatS bbOffsetCheckLlim;
    
    FloatS bbPathGainHlim;
    FloatS bbPathGainLlim;


}DigBBLimits;




DigBBLimits GetDigBBLimits(const DIG_CAL_PATH &path, const DIG_TERM &termination);
RFNHDigBBGainS PathToGain(const DIG_CAL_PATH &path);
StringS PathToString(const DIG_CAL_PATH &path);
RFNHDigBBImpedanceS TermToImpedance(const DIG_TERM &termination);
StringS TermToString(const DIG_TERM &termination);
FloatS MeasureDcWithDig(const unsigned &nonZeroBasedChannel);
double GetCableLoss(const unsigned &port, const double &frequency);

#endif
 
