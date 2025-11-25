////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation   2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Katie Levis (kgraham)
// Module:      UTLRFUserCal.h
// Created:     May 2, 2011
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/2/11   KL  Initial implementation kgraham_UOXRF_134126

//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/idrivers/include/user/UTLRFUserCal.h
//
////////////////////////////////////////////////////////////////////////////////
#pragma once
#include <string>
#include <list>
#include <set>
#include <map>
#include <vector>
#include "PinVars.h"
#include "UnsignedVars.h"
#define UTL_RF_MAX_NUM_PORTS 32

namespace UTL
{

typedef double FACTOR_TYPE;

typedef std::vector<FACTOR_TYPE> sParameterData;

typedef std::map<double,sParameterData> s2pData;

typedef s2pData::iterator  s2pMapIter; 




 




enum RF_SPARAMETER
{
  RF_S11,
  RF_S21,
  RF_S12,
  RF_S22,
};


enum RF_USER_CAL_FORMAT
{
  RF_MA,  // linear magnitude angle polar
  RF_RI,  // cartesian real, imaginary
  RF_DB,  // log magnitude angle polar
};

enum RF_USER_DATA_FORMAT
{
	RF_REAL,  // cartesian real
	RF_IMAG,  // cartesian imaginary
	RF_MAG,   // linear magnitude
	RF_ANG,   // linear angle
	RF_MA_PAIR, // linear magnitude angle polar pair
	RF_RI_PAIR  // cartesian real, imaginary pair
};

  struct s2pInfo
  {
    std::string freqUnits;
    RF_USER_CAL_FORMAT format;
    double referenceResistance;
  };



class RFUserCal{



     // Hyper link replaced by text in note <a href="http://vhdl.org/ibis/connector/touchstone_spec11.pdf">TouchStone File Format Specification</a> used for files to Write() and Load().
     
public:

  // Construct the object for a given number of frequencies:

  RFUserCal (const PinML& pins, const UnsignedS mux_lines = 1, const BoolS& facing_rf_port = true);
  RFUserCal (const PinML& pins, const UnsignedS mux_lines, const BoolS1D& facing_rf_port);

  // Construct the object for reading from file:
  // Destruct the object:
      

  ~RFUserCal();

  // Load and write from a file path. The format (mag/angle vs. 
  // real/img) is detected automatically at read time and specified
  // by the user at write time.
  // 

  void Load (const char* file_path);


  void Write (const char * file_path, RF_USER_CAL_FORMAT format, const BoolS& preservePinDirection = true);

  // Access the cal factors for given site, pin index, test and 
  // filter frequencies:
  // 



  void SetMagnitude 	(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS mag);
  

void SetAngle 		(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS angle);

  void SetReal 			(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS real);

  void SetImaginary 	(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS img);



  FloatS GetMagnitude(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);

  FloatS GetAngle 	(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);

  FloatS GetReal 	(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);

  FloatS GetImaginary(SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);


  void SetMAPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS mag, FloatS ang);


  void SetRIPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS real, FloatS imag);


  FloatS1D GetRIPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);


  FloatS1D GetMAPair (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter);



FloatS1D GetFrequencyList(SITE site, UnsignedS pin_index);



  void turnOff();


  void turnOn();



  bool isOn();



  
  void SelectMuxLine(const UnsignedS line);

  FloatS1D GetRIPair (int chan, FloatS test_freq, RF_SPARAMETER parameter);

private:


  void initialize (const PinML& pins, const UnsignedS mux_lines, const BoolS1D& facing_rf_port);
  std::string getFormatStr(RF_USER_CAL_FORMAT format);
  RF_USER_CAL_FORMAT getFormatFromStr(std::string format);
  bool loadS2PDir(const char *s2pDir);
  bool parseFileName(std::string fileName, unsigned int &port, unsigned int &line);
  bool loadS2PFiles(const char *s2pDir);
  bool parseS2P(const char *fileName, unsigned int port, unsigned int mux_line);
  FloatS GetValue (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, RF_USER_DATA_FORMAT valueType);
  void SetValue (SITE site, UnsignedS pin_index, FloatS test_freq, RF_SPARAMETER parameter, FloatS val, FloatS val2, RF_USER_DATA_FORMAT valueType);
  void convertS2PDataMap(RF_USER_CAL_FORMAT fromFormat, RF_USER_CAL_FORMAT toFormat);

  const PinML s2pPins;
  bool S2PPortList[UTL_RF_MAX_NUM_PORTS + 1];
  bool S2PPortIsFacingRF[UTL_RF_MAX_NUM_PORTS + 1];
  std::vector<s2pInfo> RFUserCalS2P;
  std::vector<std::vector<s2pData> > s2pDataMap;

  bool on;
  bool mux_mode;
  unsigned int mux_line;

  FloatS GetPowerOffset (SITE site, UnsignedS pin_index, FloatS test_freq);

  const PinML& getPins()
  {
	  return s2pPins;
  }

};


}
