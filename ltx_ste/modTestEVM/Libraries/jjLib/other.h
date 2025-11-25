
#ifndef OTHER_H
#define OTHER_H

#include <Unison.h>
#include <vector>
#include <algorithm>


#define O_STS_OK 0
#define O_FILE_READ_ERROR -1

using namespace std;

enum FileFormat{BES=0, LES, BED, LED, ASC};

/////////////////////////////////////////////////////////////
FloatM      GetRfCalFactor  (const PinM         msrPin );
void        Print_getRFMsr  (const PinM         &MSR);

void        Wait_ms         (const FloatS&      Time);
void        BrakeHere       (const BoolS        enableBreak);

Sites       IntToSites      (const int          siteI);
Sites       IntToSite       (const int          siteI);

StringS     IntToPortS      (const IntS         portI);
StringS     PortToPortS     (const UnsignedS    portI);

UnsignedS   GetLbPort       (const UnsignedS    sPort);
UnsignedS   GetRfAvgN       (const FloatS       rfMsrRng);
FloatS      FloatMtoFloatS  (const FloatM       floatMv);

void        simp_plot_mk    (const BasicVar &myvar, const StringS &varname, const PLOT_DISPLAY_TYPE plot_type);

void        TimeToDbm       (const FloatS1D &time_a   , FloatS1D &dbm_a  , int filterN=1);
void        TimeToDbm       (const FloatM1D &timeMSa  , FloatM1D &dbmMSa , int filterN=1);

void        TimeToDbmComplex(const FloatM1D &time_a   , FloatM1D &dbm_a  , int filterN=1);
void        TimeToPwrComplex(const FloatM1D &time_a   , FloatM1D &pwr_a);

void        PwrToDbm        (const FloatM1D &pwrMSa   , FloatM1D &dbmMSa,  int filterN=1);

FloatM1D    ShiftSpectrum   (const FloatM1D &complexMSa);
void        SortWave        (const FloatM1D &inWaveMSa, UnsignedS m, UnsignedS n, FloatM1D &outWaveMSa);
void        Scale_XsinX     (FloatS1D &I_array, FloatS1D &Q_array);
FloatS      CalcPAR         (const FloatS1D &i_ary, const FloatS1D &q_ary );

UnsignedS   IsOdd           (const UnsignedS sPort);
UnsignedS   IsEven          (const UnsignedS sPort);

FloatS      MSEfficiency    (const FloatS testTimeSS, const FloatS testTimeMS, const UnsignedS   nSitesMS);

void        CalcStats       (                                           const  FloatS1D &in_a , FloatS1D  &stat_a);
void        PrintStats      (const  StringS  &inStr, BoolS printHeader, const  FloatS1D &in_a , FloatS1D  &stat_a);
void        PrintStats      (const  StringS  &inStr, BoolS printHeader, const  FloatM1D &in_a , FloatM1D  &stat_a);

void        Bit2Word        (const  UnsignedS1D &bit_a ,  UnsignedS1D &word_a , UnsignedS nBits);
void        Word2Bit        (const  UnsignedS1D &word_a , UnsignedS1D &bit_a  , UnsignedS nBits);

int         WriteArray      (const StringS& file_path, const FloatS1D& data, const FileFormat& data_format=BES);
int         GetArray        (const StringS& file_path,       FloatS1D& data, const FileFormat& data_format=BES);

StringS     ToStringS       (const StringS formatStr, const FloatM floatMv);

void        GetActiveSiteVector (vector<int> &activeSiteVector);

UnsignedM   GetChannel      (PinM Pin , IntM eraseSize=5);

BoolS       IsValidNhFreq   (FloatS rfFreq);


FloatM      CalcPAE             (FloatM     measuredPwrIn, FloatM measuredPwrOut, FloatM measudredItotal, FloatM supplyV);
FloatM      CalcPAE             (FloatM     measuredPwrIn, FloatM measuredPwrOut, FloatM measudredDCpwr );




#endif // OTHER_H
