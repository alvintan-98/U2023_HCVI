#include <Unison.h>
#include "HMMRFUserCal.h"
#include <math.h>
#include <algorithm>
#include <iostream>
#include <sstream>

using namespace std;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// User APIs
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

HMMRFUserCal::HMMRFUserCal(int chan, const UnsignedS mux_lines, const BoolS& facing_rf_port):
  s2pPins(UTL_VOID),channel(chan),S2PPortList(), S2PPortIsFacingRF(), s2pDataMap()
{
  initialize (chan, mux_lines, BoolS1D (1, facing_rf_port));
}

void HMMRFUserCal::initialize (const int chan, const UnsignedS mux_lines, const BoolS1D& facing_rf_port)
{

  on = true;
  if (mux_lines == 1)
    mux_mode = false;
  else
    mux_mode = true;

  mux_line = 0;
  HMMRFUserCalS2P.resize(mux_lines);
  s2pDataMap.resize(mux_lines);

  for (int i = 0; i < mux_lines; i++) {
    s2pDataMap[i].resize(UTL_RF_MAX_NUM_PORTS + 1);
    HMMRFUserCalS2P[i].format = HMM_RF_RI;
    HMMRFUserCalS2P[i].freqUnits = "Hz";
    HMMRFUserCalS2P[i].referenceResistance = 50;
  }

  int numFacingRfPins = facing_rf_port.GetSize();
  S2PPortIsFacingRF[chan] = facing_rf_port[0];
  S2PPortList[chan] = true;
}

HMMRFUserCal::~HMMRFUserCal()
{
}

string HMMRFUserCal::getFormatStr(HMM_RF_USER_CAL_FORMAT format)
{
  switch (format) 
  {
    case HMM_RF_RI:
      return "RI";
    case HMM_RF_MA:
      return "MA";
    case HMM_RF_DB:
      return "DB";
  }
  return "Invalid";
}

// Write: Writes new .s2p files into given path, in the given format. Will write one file for each
// Currently only RI format is supported
void HMMRFUserCal::Write(const char *filePath , HMM_RF_USER_CAL_FORMAT format, const BoolS & preservePinDirection)
{
  bool DEBUG_USER_CAL = false;
  if ( getenv("RF32_DEBUG_USER_CAL_OBJECT") )	DEBUG_USER_CAL = true;
  if ( DEBUG_USER_CAL )	cout << "Inside Write for User Cal Object"  << endl;
  std::string path(filePath);

  s2pDataHmm::iterator myMapiter;
  for ( int chan_num = 0; chan_num <= 32; chan_num++ )
  {
    myMapiter = s2pDataMap[mux_line][chan_num].begin();
    if ( myMapiter != s2pDataMap[mux_line][chan_num].end() )	// there is something in the map
    {
      stringstream ss;
      ss << path;
      if (path.compare(path.length()-1, 1, "/") != 0) ss << "/";
      ss << "RF_" << chan_num;
      if (mux_mode) ss << "_" << mux_line+1;
      ss << ".s2p";
      string fullPath = ss.str();

      if ( DEBUG_USER_CAL )	cout << "Write:  fullPath = " << fullPath  << endl;

      FILE *fp = fopen(fullPath.c_str(), "w+");
      if ( !fp )
      {
        std::string errmsg;
        errmsg = "Invalid file path " + fullPath + " passed in with HMMRFUserCal.Write()";
        std::cout << errmsg.c_str() << std::endl;
        return;
      }

      fprintf(fp, "! File created using LTX-Credence HMMRFUserCal Class \n"); 
      fprintf(fp, "# %s S %s R %7.2f \n", HMMRFUserCalS2P[mux_line].freqUnits.c_str(), getFormatStr(format).c_str(), HMMRFUserCalS2P[mux_line].referenceResistance); 
      fprintf(fp, "!  Frequency     S11          S11        S21         S21        S12         S12        S22          S22\n");

      sParamData::const_iterator p1;

      for ( ; myMapiter !=  s2pDataMap[mux_line][chan_num].end() ; myMapiter++ )
      {
        // store the frequency in the file
        double freq = myMapiter->first;
        fprintf(fp, "%12.1f   ", freq);
        int rowCount = 0;
        double rowData [8] = {0.0};

        for ( p1 = myMapiter->second.begin(); p1 != myMapiter->second.end(); p1++ )
        {
          double val = *p1;
          rowData[rowCount] = val;
          rowCount++;			       
        }
        //if a channel's s2p was declared inverted by facing_rf_port= false, we want Write to flip the factors back by default so the user gets the same
        //file. preservePinDirection can be set to false to have Write always return a version with the direction used in our internal data.
        if (S2PPortIsFacingRF[chan_num] == false && preservePinDirection == false)
        {
          std::cout << "Flipping factors\n"; 
          double temp = rowData[0];
          double temp2 = rowData[1];

          rowData[0] = rowData[6];
          rowData[1] = rowData[7];

          rowData[6] = temp;
          rowData[7] = temp2;

          temp = rowData[2];
          temp2 = rowData[3];

          rowData[2] = rowData[4];
          rowData[3] = rowData[5];

          rowData[4] = temp;
          rowData[5] = temp2;
        }

        for (rowCount = 0; rowCount < 8; rowCount++)
          fprintf(fp, "%20.17f   ", rowData[rowCount]);

        fprintf(fp, "\n"); // next line
      } //freq loop

      fclose(fp);
    } //if(!s2pDataMap[mux_line][chan_num]->empty())
  } // chan_num loop

}



//SetValue : Internal function used with all the set methods of the api (including setPair's)
void HMMRFUserCal::SetValue (SITE site, UnsignedS pin_index, FloatS 
    test_freq, HMM_RF_SPARAMETER parameter, FloatS val, FloatS val2, HMM_RF_USER_DATA_FORMAT valueType)
{
  s2pMapIterHmm mapIterator = s2pDataMap[mux_line][channel].find((double)test_freq);
  int indexChanged = -1;

  int xSlot;
  int ySlot;

  switch (parameter) 
  {
    case HMM_RF_S11:
      xSlot = 0;
      ySlot = 1;
      break;
    case HMM_RF_S21:
      xSlot = 2;
      ySlot = 3;
      break;
    case HMM_RF_S12:
      xSlot = 4;
      ySlot = 5;
      break;
    case HMM_RF_S22:
      xSlot = 6;
      ySlot = 7;
      break;
    default:
      cout << "Invalid parameter passed!";
      return;
  }

  sParamData myData (8,0);
  bool newRow = false;
  bool isPair = false;

  if (mapIterator == s2pDataMap[mux_line][channel].end()) 
  {
    //data for given frequency does not yet exist in s2pData
    newRow = true;
  }
  else
  {
    //->first = frequency, ->second = sParameter Data (4 complex values (real-imag pairs), s11, s21, s12, s22)
    myData = mapIterator->second;
  }

  HMM_RF_USER_CAL_FORMAT DataFormat = HMMRFUserCalS2P[mux_line].format;

  if (DataFormat == HMM_RF_RI) 
  {
    if (valueType == HMM_RF_RI_PAIR) 
    {
      isPair = true;
      indexChanged = xSlot;
      //std::cout << "xSlot: " << xSlot << std::endl;
      //std::cout << "ySlot: " << ySlot << std::endl;
      //std::cout << "val: " << val << std::endl;
      //std::cout << "val2: " << val2 << std::endl;
      myData[xSlot] = val;
      myData[ySlot] = val2;
    }
    else
    {
      std::cout << "Error: Unknown or unsupported format of data being inserted into map." << std::endl;
      return;
    }
  }

  if (newRow) 
    s2pDataMap[mux_line][channel].insert( pair<double, sParamData>(test_freq, myData));
  else
  {
    sParamData::iterator p1;
    int pCount = 0;
    for ( p1 = mapIterator->second.begin(); p1 != mapIterator->second.end(); p1++ )	// vector iterator
    {
      if (pCount == indexChanged) 
      {
        *p1 = myData[pCount];
      }
      //if we're inserting a pair, we will also insert indexChanged + 1
      else if (isPair && (pCount == indexChanged + 1)) 
      {
        *p1 = myData[pCount];
      }
      pCount++;
    }
  }
}

// SetRIPair: Set a Real-Imaginary pair for a given site, pin index, frequency and S Parameter
void HMMRFUserCal::SetRIPair   (SITE site, UnsignedS pin_index, FloatS test_freq, HMMRFUserCal::HMM_RF_SPARAMETER parameter, FloatS real, FloatS imag)
{
  SetValue(site,pin_index,test_freq,parameter, real, imag, HMM_RF_RI_PAIR);
}

// turnOff: Turns off use of S2P User Cal in the current setup 
void HMMRFUserCal::turnOff()
{
  on = false;
}

// turnOn: Turns on the user of S2P User Cal in the current setup
void HMMRFUserCal::turnOn()
{
  on = true;
}

//isOn: Checks if the  
bool HMMRFUserCal::isOn()
{
  return on;
} 

// SelectMuxLine: Select one line of a 1:N mux
// User's parameter is 1-based, internal storage is 0-based
void HMMRFUserCal::SelectMuxLine(const UnsignedS line)
{
  if (line > s2pDataMap.size()) {
    std::cout << "Warning: Mux Line number is too large, setting to 1" << std::endl;
    mux_line = 0;
  }
  else
    mux_line = line - 1;
} 
