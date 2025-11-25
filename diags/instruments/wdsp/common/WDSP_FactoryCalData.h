#pragma once

#include <iostream>
#include <map>

class WDSPFactoryCal{
  public:
    //                 <freq,calFactor>
    typedef std::map <double,double> freqMap;
    static const int numOfFilters = 8;
    static const int numOfPorts = 8;

    WDSPFactoryCal() {};
    static WDSPFactoryCal &reference();
    bool LoadCalFactors(std::string genSerialNum); // From calfile to data struct for all Chans
    bool LoadCalFactors(int chan, std::string genSerialNum); // From calfile to data struct for specific chan
    //void SaveCalFile(int chan, bool testPassed, std::vector<calFactorTuple> calFactorVec);
    
    freqMap GetFreqCalFactors(int chan, int filter); // Return map of freq,val for specified filter
    bool GetSourceCalFactor(freqMap map, double freq, double &calFactor, bool verbose); // Return actula calfactor

    void DumpCalData();

  private:
    //<chan,filter,(freq,calFactor)>
    std::array<std::array<freqMap,numOfFilters+1>,numOfPorts+1> filtFreqMaps;
    WDSPFactoryCal(WDSPFactoryCal const &)=delete;
    WDSPFactoryCal &operator=(WDSPFactoryCal const &)=delete;
};
