#include "WDSP_FactoryCalData.h"
#include <sstream>
#include "include/dev/UnisonDriver.h"

namespace {
  bool fileExists(const std::string& filename)
  {
    struct stat buf;
    if (stat(filename.c_str(), &buf) != -1)
      return true;
    return false;
  }
}


WDSPFactoryCal &WDSPFactoryCal::reference() {
  static WDSPFactoryCal instance;
  return instance;
}

#if 0
void WDSPFactoryCal::SetCalFactor(int filter, freqMap map)
{
  filtFreqMaps[filter] = map;
}
#endif

bool WDSPFactoryCal::LoadCalFactors(std::string genSerialNum)
{
  int filter(0);
  double freq(0);
  double val(0);
  for (int chan(0); chan <= 7; ++chan) {
    std::stringstream filePath;  
    std::stringstream chanToLoad;
    int channelToLoad(chan/2 + 1);
    chanToLoad << channelToLoad;
    if ((chan % 2) == 0) 
      chanToLoad << "A";
    else
      chanToLoad << "B";
    
    filePath  << "/opt/ltx/testers/" << SYS.GetTesterName() 
      << "/calfiles/SGMA_Cal_SN" << genSerialNum 
      << "_Chan" << chanToLoad.str();

    if(fileExists(filePath.str())){
      std::ifstream fin(filePath.str());
      // Opening may fail, always check
      if (!fin) { 
        std::cout << "Warning, could not open cal file for chan " << chanToLoad.str() << std::endl; 
        //return false;
      }
      else {
        std::string ignoreData; // Ignore first line (comments)     
        getline(fin, ignoreData);
        while (fin >> filter >> freq >> val)
          //std::cout << "Filter: " << filter << "\tFreq: " << freq << "\tVal: " << val << std::endl;
          filtFreqMaps[chan+1][filter][freq]= val; 
      }
    }
    else {
        std::cout << "Warning, cal file for chan " << chanToLoad.str() << " does not exist" << std::endl;
    }
  }
  return true;
}

bool WDSPFactoryCal::LoadCalFactors(int chan, std::string genSerialNum)
{
  int filter(0);
  double freq(0);
  double val(0);
  std::stringstream filePath;  
  filePath  << "/opt/ltx/testers/" << SYS.GetTesterName() 
            << "/calfiles/SGMA_Cal_SN" << genSerialNum 
            << "_Port" << chan;

  if(fileExists(filePath.str())){
    std::ifstream fin(filePath.str());
    // Opening may fail, always check
    if (!fin) { 
      std::cout << "Warning, could not open cal file." << std::endl; 
      return false;
    }

    std::string ignoreData; // Ignore first line (comments)     
    getline(fin, ignoreData);
    while (fin >> filter >> freq >> val)
      //std::cout << "Filter: " << filter << "\tFreq: " << freq << "\tVal: " << val << std::endl;
      filtFreqMaps[chan][filter][freq]= val; 
  }
    return true;
}

#if 0
void WDSPFactoryCal::SaveCalFile(bool testPassed)
{
}
#endif
WDSPFactoryCal::freqMap WDSPFactoryCal::GetFreqCalFactors(int chan, int filter)
{
  WDSPFactoryCal::freqMap map;
  try {
    map = filtFreqMaps[chan][filter];
  } catch (const std::exception& e) {
    std::cout << " a standard exception was caught, with message '"
      << e.what() << "'\n";
  }
  return map;
}

bool WDSPFactoryCal::GetSourceCalFactor(freqMap map, double freq, double &calFactor, bool verbose)
{
  if (verbose) {
    for (auto &x : map) {
      std::cout << x.first << " " << x.second << std::endl;
    }
  }
  
  if (map.empty()){
    std::cout << "Warning, No calfactors found for requested chan/filter" << std::endl;
    calFactor = 0;
    return false;
  }

  if(map.count(freq) > 0) {
    // Frequency found in calfile
    calFactor = map[freq];
  }
  else {
    // not found, interpolate the cal value
    if(verbose) std::cout << "Frequency " << freq  << "Hz"<< " Not found in calfile" << std::endl;

    // if we are beyond the limits, return first/last element
    if (freq < map.begin()->first) {
      std::cout << "Frequency " << freq << "Hz" << " is less than the smallest calibrated frequency " << map.begin()->first
        << "Hz" << " Applying offset for the smallest calibrated frequency" << std::endl;
      calFactor = map.begin()->second;
      return true;
    }
    if (freq > map.rbegin()->first) {
      std::cout << "Frequency " << freq << "Hz" << " is larger than the largest calibrated frequency " << map.rbegin()->first
        << "Hz" << " Applying offset for the largest calibrated frequency" << std::endl;
      calFactor = map.rbegin()->second;
      return true;
    }

    auto lower = map.lower_bound(freq) == map.begin() ? map.begin() : --( map.lower_bound(freq)) ;
    auto upper = map.upper_bound(freq);

    // Offset_desired = Offset1+  ((Freq_desired-Freq1)/(Freq2-Freq1)) * (Offset2-Offset1)    
    calFactor = lower->second + ((freq - lower->first) / ((upper->first) - (lower->first))) * (upper->second - lower->second);

    if (verbose) {
      std::cout << "Interpolating the Calibration:" << std::endl
        << "Requested Frequency: " << freq << "Hz" << std::endl
        << "Lower Frequency: " << lower->first << "Hz" << std::endl
        << "Lower Offset: " << lower->second << "dBm" << std::endl
        << "Upper Frequency: " << upper->first << "Hz" << std::endl
        << "Upper Offset: " << upper->second << "dBm" << std::endl
        << "Offset Applied: " << calFactor  << "dBm" << std::endl;
      std::cout << std::endl;
    }
  }
  return true;
}


void WDSPFactoryCal::DumpCalData() {
  std::cout << "Dumping Cal Data" << std::endl;
  for (int chan(1); chan <= 8; ++chan)
    for (int fil(1); fil <= 8; ++fil)
        for (auto &pair : filtFreqMaps[chan][fil])
          std::cout << "Chan: " << chan << " Filter: " << fil << " Freq: " << pair.first << " Val: " << pair.second << std::endl;

#if 0
  for (auto &chan : filtFreqMaps) {
    for (auto &fil : chan)
      for (auto &pair : fil)
        std::cout << "Filter: " << 0 << " Freq: " << pair.first << " Val: " << pair.second << std::endl;
  }
#endif
}

