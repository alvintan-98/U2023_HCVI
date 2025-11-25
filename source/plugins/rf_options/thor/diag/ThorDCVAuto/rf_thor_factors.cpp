//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// local
#include "rf_thor_factors.h"

// c++
#include <vector>


using namespace RFS;
using namespace UTL;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_FACTORS methods
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
THOR_FACTORS::THOR_FACTORS() :
    m_portPosition {
        {std::make_pair(HPRF1,  1), {  0, "HP1-J1THRU.s2p"   } },
        {std::make_pair(HPRF1,  5), {  1, "HP1-J5THRU.s2p"   } },
        {std::make_pair(HPRF1,  9), {  2, "HP1-J9PAD.s2p"    } },
        {std::make_pair(HPRF2, 13), {  3, "HP2-J13THRU.s2p"  } },
        {std::make_pair(HPRF2, 17), {  4, "HP2-J17PAD.s2p"   } },
        {std::make_pair(HPRF3, 21), {  5, "HP3-J21THRU.s2p"  } },
        {std::make_pair(HPRF3, 25), {  6, "HP3-J25PAD.s2p"   } },
        {std::make_pair(HPRF4, 19), {  7, "HP4-J19PAD.s2p"   } },
        {std::make_pair(HPRF4, 29), {  8, "HP4-J29THRU.s2p"  } },
        {std::make_pair(RX1,    4), {  9, "RX1-J4THRU.s2p"   } },
        {std::make_pair(RX2,   10), { 10, "RX2-J10THRU.s2p"  } },
        {std::make_pair(RX3,   16), { 11, "RX3-J16THRU.s2p"  } },
        {std::make_pair(RX4,    6), { 12, "RX4-J6THRU.s2p"   } },
        {std::make_pair(RX5,   32), { 13, "RX5-J32THRU.s2p"  } },
        {std::make_pair(RX6,   18), { 14, "RX6-J18THRU.s2p"  } },
        {std::make_pair(RX7,   28), { 15, "RX7-J28THRU.s2p"  } },
        {std::make_pair(RX8,   22), { 16, "RX8-J22THRU.s2p"  } },
        {std::make_pair(RX9,   24), { 17, "RX9-J24THRU.s2p"  } },
        {std::make_pair(RX10,  26), { 18, "RX10-J26THRU.s2p" } },
        {std::make_pair(RX11,  20), { 19, "RX11-J20THRU.s2p" } },
        {std::make_pair(RX12,  30), { 20, "RX12-J30THRU.s2p" } },
        {std::make_pair(RX13,  12), { 21, "RX13-J12THRU.s2p" } },
        {std::make_pair(RX14,   2), { 22, "RX14-J2THRU.s2p"  } },
        {std::make_pair(RX15,   8), { 23, "RX15-J8THRU.s2p"  } },
        {std::make_pair(RX16,  14), { 24, "RX16-J14THRU.s2p" } },
        {std::make_pair(TRX1,   7), { 25, "TRX1-J7THRU.s2p"  } },
        {std::make_pair(TRX2,  15), { 26, "TRX2-J15THRU.s2p" } },
        {std::make_pair(TRX3,  23), { 27, "TRX3-J23THRU.s2p" } },
        {std::make_pair(TRX4,  31), { 28, "TRX4-J31THRU.s2p" } }
        //added temporarily for debug
        /*
          {std::make_pair(TRX3,   300),  { 29, "trx3_hprf3_through.s2p" } }, 
          {std::make_pair(TRX3,   301),  { 30, "trx3_hprf3_10dB.s2p"    } }, 
          {std::make_pair(TRX3,  3110),  { 31, "short_trx3.s2p"         } }, 
          {std::make_pair(HPRF3, 3220),  { 32, "short_hprf3.s2p"        } }, 
          {std::make_pair(TRX3,  3111),  { 33, "open_trx3.s2p"          } }, 
          {std::make_pair(HPRF3, 3221),  { 34, "open_hprf3.s2p"         } }, 
          {std::make_pair(TRX3,  3113),  { 35, "mis_trx3.s2p"           } }, 
          {std::make_pair(HPRF3, 3223),  { 36, "mis_hprf3.s2p"          } }, 
          {std::make_pair(TRX3,  3112),  { 37, "load_trx3.s2p"          } }, 
          {std::make_pair(HPRF3, 3222),  { 38, "load_hprf3.s2p"         } }, 
 
          {std::make_pair(TRX4,   300),  { 39, "trx4_hprf4_through.s2p" } }, 
          {std::make_pair(TRX4,   301),  { 40, "trx4_hprf4_10dB.s2p"    } }, 
          {std::make_pair(TRX4,  3110),  { 41, "short_trx4.s2p"         } }, 
          {std::make_pair(HPRF4, 3220),  { 42, "short_hprf4.s2p"        } },
          {std::make_pair(TRX4,  3111),  { 43, "open_trx4.s2p"          } },
          {std::make_pair(HPRF4, 3221),  { 44, "open_hprf4.s2p"         } },
          {std::make_pair(TRX4,  3113),  { 45, "mis_trx4.s2p"           } },
          {std::make_pair(HPRF4, 3223),  { 46, "mis_hprf4.s2p"          } },
          {std::make_pair(TRX4,  3112),  { 47, "load_trx4.s2p"          } }, 
          {std::make_pair(HPRF4, 3222),  { 48, "load_hprf4.s2p"         } }
        */
     },
    _factors()
{
    // intentionally left blank
} 

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// LB_FACTORS::Init()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool THOR_FACTORS::Init(const std::string path)
{
    // define file name prefix
    std::string dir = path ; 
    // build list of # of files to read
    
    // for each file
    for(std::map<std::pair<ThorPortS, int>, calInfo>::iterator i_file = m_portPosition.begin(); i_file != m_portPosition.end(); i_file++)
    {
        calInfo info = (*i_file).second;
      // define complete file name
      std::string path(dir);
      path += info.fileName; 

      // read data from text file into vector
      std::vector<ZDATA> data;
      FILE* handle = fopen(path.c_str(), "rt");
      if (handle)
      {
        char line[1000] = {""};
        bool lineRead = false;
        lineRead = fgets(line, 1024, handle);
        while ((line[0] == '#') || (line[0] == '!'))
          lineRead = fgets(line, 1024, handle);
        while (lineRead)
        {
          ZDATA zdata;
          double v[8];
          sscanf(line, "%lf %lf %lf %lf %lf %lf %lf %lf %lf", &zdata.frequency, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7]);
          for (int s = 0 ; s < 4 ; s++)
            zdata.sparam[s] = CComplex(v[s*2], v[s*2+1]);
          data.push_back(zdata);
          lineRead = fgets(line, 1024, handle);
        }
        fclose(handle);
      }
      else
      {
        std::cout << "THOR LB: Unable to open " << path << "." << std::endl;
        continue;
      }

      // if valid data
      if (data.size())
      {
        // for each port (1 or 4)
        std::vector<int> param = {11,21,12,22};
        // for each frequency
        SPFrequencies frequencies;
        for (size_t i_frequency = 0 ; i_frequency < data.size() ; i_frequency++)
        {
            // build sparam object and add to list
            SPValue sparam;
            for (size_t i_sparam = 0 ; i_sparam < param.size() ; i_sparam++)
              sparam.Set(param[i_sparam], data[i_frequency].sparam[i_sparam]);
            frequencies.push_back(SPFrequency(data[i_frequency].frequency, sparam));
            
        }
        
        // add sparam to main list
        std::pair<ThorPortS, int> ports = (*i_file).first;
        _factors.Add(SPPorts({ info.pos }), frequencies);

      }
      else
      {
        std::cout << "THOR ADAPTER Calibration Fixture: ERROR: No data available." << std::endl;
        return false;
      }
    }
  std::cout << "THOR ADAPTER Calibration Fixture: Calibration factors uploaded." << std::endl;
  return true;
}



void THOR_FACTORS::GetSParams(const ThorPortS port1, const int port2, FloatS Frequency, FloatS1D& params)
{
    calInfo info = m_portPosition.at(std::make_pair(port1, port2));
    SPFrequencies cal = _factors.Get(info.pos, Frequency);
    params.Resize(8);
    if (!cal.size()) {
        return;
    }
    unsigned short sp[] = { 11, 21, 12, 22 };
    unsigned short factor = 0;
    for (unsigned short i = 0; i < 4; i++) {
        params[factor++] = cal.Get((double)(Frequency)).Get(sp[i]).Re();
        params[factor++] = cal.Get((double)(Frequency)).Get(sp[i]).Im();
    }
}
