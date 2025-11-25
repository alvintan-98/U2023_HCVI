#pragma once
#include <string>
#include <list>
#include <set>
#include <map>
#include <vector>
#include "PinVars.h"
#include "UnsignedVars.h"
#define UTL_RF_MAX_NUM_PORTS 32

typedef std::vector<double> sParamData;
typedef std::map<double,sParamData> s2pDataHmm;
typedef s2pDataHmm::iterator  s2pMapIterHmm; 

enum HMM_RF_USER_CAL_FORMAT
{
  HMM_RF_MA,  ///< linear magnitude angle polar
  HMM_RF_RI,  ///< cartesian real, imaginary
  HMM_RF_DB,  ///< log magnitude angle polar
};

enum HMM_RF_USER_DATA_FORMAT
{
	HMM_RF_REAL,  ///< cartesian real
	HMM_RF_IMAG,  ///< cartesian imaginary
	HMM_RF_MAG,   ///< linear magnitude
	HMM_RF_ANG,   ///< linear angle
	HMM_RF_MA_PAIR, ///< linear magnitude angle polar pair
	HMM_RF_RI_PAIR  ///< cartesian real, imaginary pair
};

struct HMMs2pInfo
{
  std::string freqUnits;
  HMM_RF_USER_CAL_FORMAT format;
  double referenceResistance;
};

class HMMRFUserCal{

public:
  enum HMM_RF_SPARAMETER
  {
    HMM_RF_S11,
    HMM_RF_S21,
    HMM_RF_S12,
    HMM_RF_S22,
  };


  HMMRFUserCal (int chan, const UnsignedS mux_lines, const BoolS& facing_rf_port = true);
  ~HMMRFUserCal();

  void Write (const char * file_path, HMM_RF_USER_CAL_FORMAT format, const BoolS& preservePinDirection = true);
  void SetRIPair (SITE site, UnsignedS pin_index, FloatS test_freq, HMMRFUserCal::HMM_RF_SPARAMETER parameter, FloatS real, FloatS imag);
  void turnOff();
  void turnOn();
  bool isOn();

  void SelectMuxLine(const UnsignedS line);
  FloatS1D GetRIPair (int chan, FloatS test_freq, HMM_RF_SPARAMETER parameter);

private:
  void initialize (const int chan, const UnsignedS mux_lines, const BoolS1D& facing_rf_port);
  std::string getFormatStr(HMM_RF_USER_CAL_FORMAT format);
  void SetValue (SITE site, UnsignedS pin_index, FloatS test_freq, HMM_RF_SPARAMETER parameter, FloatS val, FloatS val2, HMM_RF_USER_DATA_FORMAT valueType);
  void convertS2PDataMap(HMM_RF_USER_CAL_FORMAT fromFormat, HMM_RF_USER_CAL_FORMAT toFormat);

  const PinML s2pPins;
  int channel;
  bool S2PPortList[UTL_RF_MAX_NUM_PORTS + 1];
  bool S2PPortIsFacingRF[UTL_RF_MAX_NUM_PORTS + 1];
  std::vector<HMMs2pInfo> HMMRFUserCalS2P;
  std::vector<std::vector<s2pDataHmm> > s2pDataMap;

  bool on;
  bool mux_mode;
  unsigned int mux_line;

  const PinML& getPins(){
	  return s2pPins;
  }
};
