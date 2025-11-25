#ifndef _FEM_FACTORY_H_
#define _FEM_FACTORY_H_

#include <string>
#include <vector>
#include "AWG.h"
#include "SRC.h"
#include "FEM.h"
#include "SYNTH.h"
#include "PowerMeter.h"
#include "NightHawkBox.h"

typedef struct
{
    std::vector<double>voltagestart;
    std::vector<double>voltagestop;
    std::vector<double>savedoffset;
    std::vector<double>savedgain;
    double freq;

} calibrationdata;



typedef struct
{
    double dsa1val;
    double dsa2val;
    double dsa3val;
    GainPath path;


} SourceCalPath;
//void SetupReceiver(NhPort port, double CarrierFreq, double IfFreq, GainPath path, double rxdsa, double ifdsa);
SourceCalPath GetDefaultCalPathSource(double CarrierFreq);
//void SetupCWSource(NhPort port, double CarrierFreq, float dsa1, float dsa2, float dsa3,GainPath path );
void RmsDetectorCalibration();
void CreateDefaultFreqList(std::vector<double> &freqs);
void getOffsetGain(const double &voltmeasured, const calibrationdata &thedata, double &offset, double &gain);
void DebugSetSource(FloatS freq, FloatS level);
void SetSourceLevel(double frequency, double level);
//void SetSourceLevel(std::vector<unsigned> ports, double frequency, std::vector<double> levels);

//unsigned long MakeRangeKey( GainPath path,double dsa1value, double dsa2value);
#endif
